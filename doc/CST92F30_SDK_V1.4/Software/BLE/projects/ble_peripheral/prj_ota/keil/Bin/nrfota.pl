#!/bin/perl
#使用该脚本需安装ActivePerl软件
#命令使用方式：
#perl nrfota.pl [bin filename] [bin type]
#bin filename:bin文件名称，如不输入，默认为cst92f30.bin
#bin type:bin文件类型，0为bootloader，1为application. 如不输入，默认为1
#例如: perl nrfota.pl cst92f30.bin 1

use File::Copy;
use Archive::Zip;# imports

$cmdNum = @ARGV;
$perlVersion = "1.0";
$binFileName = "cst92f30.bin";
$datFileName = "cst92f30.dat";
$binFileType = 1;   #0,bootloader; 1,application
if($cmdNum >= 1) {
    $binFileName = $ARGV[0];
    
    #获取文件名称
    my @splitTemp = split(/\./, $binFileName);
    my $splitLen = @splitTemp;
    if($splitLen != 2 || $splitTemp[1] ne "bin") {
        printf "Input file format is error!\n";
        exit 0;
    }
    $datFileName = "$splitTemp[0].dat";
}
if($cmdNum >= 2) {
    $ARGV[1]=~ /(\d+)/;
    $binFileType = $1;
}
if($binFileType == 0) {
    printf "nrfota bootloader zip file generate start, input bin filename: %s \n",$binFileName;
}
elsif($binFileType == 1){
    printf "nrfota application zip file generate start, input bin filename: %s \n",$binFileName;
}
else {
    printf "command parameter is error!\n";
    exit 0;
}
$fileLen = 0;
$crc_result = 0xFFFF;
open(BIN_FILE,"<$binFileName") or die $!;
binmode(BIN_FILE);
while(read(BIN_FILE,my $binDat,1)) { 
    $fileLen++;
    #计算checksum
    my $hex=unpack("C*",$binDat);
    CRC16_MODBUS($hex);
    #printf "%x ", $hex;
}
$crc_result = InvertUint16($crc_result);  
printf "CRC calculate: fileLen=%d, crc16=0x%x\n", $fileLen, $crc_result;

#产生dat文件
printf "Generate dat file:%s\n", $datFileName;
open(NRFOTA_DAT_FILE, ">$datFileName") or die $!;
binmode(NRFOTA_DAT_FILE);
#Device type: A 2-byte value specified by the developer that identifies the device type, for example Heart Rate Belt.
printf NRFOTA_DAT_FILE "%c%c",0xFF, 0xFF;
#Device revision: A 2-byte value that can be used to restrict the update to be accepted only on devices with a defined revision number.  
printf NRFOTA_DAT_FILE "%c%c",0xFF, 0xFF;
#Application version: A 4-byte value identifying the version of the application that is being transferred. 
#This value can be used to allow only software upgrades and prevent downgrades. No example code is provided for this feature.
printf NRFOTA_DAT_FILE "%c%c%c%c",0xFF, 0xFF, 0xFF, 0xFF;
#SoftDevices array length: A 2-byte value
printf NRFOTA_DAT_FILE "%c%c",0x01, 0x00;
#Supported SoftDevices: A list of 2-byte values identifying the SoftDevices that are compatible with the application
printf NRFOTA_DAT_FILE "%c%c",0xFE, 0xFF;       #Development/any
#Checksum: A 2-byte CRC-16-MODBUS for the image to transfer.
printf NRFOTA_DAT_FILE "%c%c",$crc_result&0xff,($crc_result>>8);
close(NRFOTA_DAT_FILE);

#产生json文件
printf "Generate Json file:%s\n", manifest.json;
open(JSON_FILE, ">manifest.json");
printf JSON_FILE "{\n";
printf JSON_FILE "    \"manifest\": {\n";
if($binFileType == 0) {
    printf JSON_FILE "        \"bootloader\": {\n";
}
else {
    printf JSON_FILE "        \"application\": {\n";
}
printf JSON_FILE "            \"bin_file\": \"%s\",\n", $binFileName;
printf JSON_FILE "            \"dat_file\": \"%s\",\n", $datFileName;
printf JSON_FILE "            \"init_packet_data\": {\n";
printf JSON_FILE "                \"application_version\": 4294967295,\n";
printf JSON_FILE "                \"device_revision\": 65535,\n";
printf JSON_FILE "                \"device_type\": 65535,\n";
printf JSON_FILE "                \"firmware_crc16\": %d,\n", $crc_result;
printf JSON_FILE "                \"softdevice_req\": [\n";
printf JSON_FILE "                    65534\n";
printf JSON_FILE "                ]\n";
printf JSON_FILE "            }\n";
printf JSON_FILE "        },\n";
printf JSON_FILE "        \"dfu_version\": 0.5\n";
printf JSON_FILE "    }\n";
printf JSON_FILE "}\n";
close(JSON_FILE);

#产生压缩包，并移除中间文件
@zipFileList = ();
@removeFileList = ();
push(@zipFileList,$binFileName);
push(@zipFileList,$datFileName);
push(@zipFileList,"manifest.json");
push(@removeFileList,$datFileName);
push(@removeFileList,"manifest.json");
$zipObj = Archive::Zip->new();# new instance
foreach $file (@zipFileList) {
    $zipObj->addFile($file);# add files
}
if($binFileType == 0) {
    if ($zipObj->writeToFileNamed('nrf_ota_bootloader.zip') != AZ_OK) {# write to disk
        print "Error in archive creation!\n";
    } else {
        print "nrf_ota_bootloader.zip file created successfully!\n";
    }

}
else {
    if ($zipObj->writeToFileNamed('nrf_ota_app.zip') != AZ_OK) {# write to disk
        print "Error in archive creation!\n";
    } else {
        print "nrf_ota_app zip file created successfully!\n";
    }
}
#移除中间文件
foreach $file (@removeFileList) {
    printf "Remove %s\n", $file;
    unlink $file ||die "can't remove diretory: $!";
}

#输出完成信息
if($binFileType == 0) {
    printf "nrfota bootloader zip file generate finish\n",$binFileName;
}
elsif($binFileType == 1){
    printf "nrfota application zip file generate finish\n",$binFileName;
}
exit 0;

#子函数实现开始
sub InvertUint8
{
    my ($src) = @_;
    $i = 0;
    $temp = 0;
    
    while($i < 8)
    {
        if($src & (1 << $i))
        {
            $temp |= 1<<(7-$i);
        }
        $i++;
    }
    $InvertDest = $temp;
    
    return $InvertDest;
}
sub InvertUint16 
{  
    my ($src) = @_;
    $i = 0;  
    $temp = 0;    
    
    while($i < 16)  
    {  
        if($src & (1 << $i))
        {          
            $temp |= 1<<(15 - $i);  
        }
        $i++;
    }  
    $InvertDest = $temp;
    return $InvertDest;
}

sub CRC16_MODBUS()
{
    my ($src) = @_;
    my $wCPoly  = 0x8005;  
    my $wChar = 0;
    $wChar = $src;  
    $wChar = InvertUint8($wChar);  
    $crc_result ^= ($wChar << 8); 
    #printf "%x ",$crc_result;
    $i = 0;  
    while($i < 8)  
    {  
        if($crc_result & 0x8000) 
        {
            $crc_result = ($crc_result << 1) ^ $wCPoly;  
        }
        else  
        {
            $crc_result = $crc_result << 1; 
        }    
        $i++;        
    }  
}
#子函数实现结束
