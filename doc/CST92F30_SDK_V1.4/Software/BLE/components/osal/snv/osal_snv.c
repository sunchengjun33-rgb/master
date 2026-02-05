#include <stdint.h>
#include "osal.h"
#include "flash.h"
#include "osal_snv.h"
#include "log.h"
#include "bcomdef.h"
#include "gapbondmgr.h"
#define NVM_BASE_ADDR           0x1107c000  //64K bytes

static int snvwr(uint32_t addr, const uint8_t*  buf, uint32_t size)
{
	int i;
	addr &= 0x00ffffff;
	if((addr%4))
  {
		return ERR_DATA_ALIGN;
	}
	size = size +3;
	size = size - (size%4);
	for(i = 0; i< size; i+=4){
		if(HalFlashWrite(addr, (uint8_t *)buf, 4)) 
    {
			return ERR_FLASH;
		}
		addr += 4;
		buf += 4;
	}
	return SUCCESS;
}
static void print_hex (const uint8 *data, uint16 len)
{
    uint16 i;

    for (i = 0; i < len - 1; i++)
    {
        LOG("%x,",data[i]);
        LOG(" ");
    }
    LOG("%x\n",data[i]);
}


uint8 osal_snv_init( void )
{
  return SUCCESS;
}

uint32_t snv_calc_addr(osalSnvId_t id)
{

  if(id >= 0x70 && id < 0x7A)
    return NVM_BASE_ADDR + 0x1000 + (id-0x70)*0x20;
  else if( (id >= BLE_NVID_GAP_BOND_START) && (id < (BLE_NVID_GAP_BOND_START+(6*GAP_BONDINGS_MAX))) )
    return NVM_BASE_ADDR + 0x20*(id-0x20);
  else
    return 0;
}

uint8 osal_snv_read( osalSnvId_t id, osalSnvLen_t len, void *pBuf)
{
  uint32_t flg;
  uint8_t  buf[32];
  uint32_t pNv = snv_calc_addr(id);

  LOG("osal_snv_read:%x %x\n",id,pNv);
  
  if(pNv == 0)
    return NV_OPER_FAILED;
  
  HalFlashRead(pNv, buf, 32);
  
  flg = BUILD_UINT32(buf[0], buf[1], buf[2], buf[3]);
  
  if(flg == 0xffffffff)
    return NV_OPER_FAILED;

  osal_memcpy(pBuf, buf+4, (uint32_t)len);
  
  print_hex(pBuf, len);
  return SUCCESS;
}

uint8 osal_snv_write( osalSnvId_t id, osalSnvLen_t len, void *pBuf)
{
  int ret = SUCCESS;
  uint32_t tmp[16];
  uint8_t* pSrc = (uint8_t*)pBuf;
  uint32_t addr = snv_calc_addr(id);
  uint8_t len1 = 0;
  uint32_t bond_addr = 0;
  print_hex(pBuf, len);

  if(addr == 0)
    return NV_OPER_FAILED;

  if( ((id-0x20)%6) == 0 )
  {
    uint8_t *buf = osal_mem_alloc(GAP_BONDINGS_MAX*32*6);

    if(buf)
    {
        bond_addr = NVM_BASE_ADDR & 0x00FFFFFF;

        HalFlashRead(NVM_BASE_ADDR, buf, GAP_BONDINGS_MAX*32*6);
        osal_memset(buf+32*(id-0x20), 0xFF, 32*6);
        HalFlashErase((NVM_BASE_ADDR>>12)&0x7F);
        HalFlashWrite(bond_addr, (uint8_t *)buf, GAP_BONDINGS_MAX*32*6);
        
        HalFlashRead(NVM_BASE_ADDR+0x1000, buf, GAP_BONDINGS_MAX*32);
        osal_memset(buf+32*((id-0x20)/6), 0xFF, 32);
        HalFlashErase(((NVM_BASE_ADDR+0x1000)>>12)&0x7F);
        HalFlashWrite(bond_addr+0x1000, (uint8_t *)buf, GAP_BONDINGS_MAX*32);
        
        osal_mem_free(buf);
    }
  }

  osal_memset(tmp, 0, 16*4);

  tmp[0] = (uint32_t)id;

  len1 = len > 16*4-4 ? 16*4-4 : len;

  osal_memcpy((void*)(tmp+1), pSrc, len1);

  ret = snvwr(addr, (const uint8_t*)tmp, len1+4);
  
  len -= len1;
  pSrc += len1;
  
  if(ret !=0)
    return NV_OPER_FAILED;

  
  while(len){
    
    len1 = len > 16*4 ? 16*4 : len;

    osal_memcpy((void*)tmp, pSrc, len1);
    ret = snvwr(addr, (const uint8_t*)tmp, len1);
    
    len -= len1;
    pSrc += len1;
  }
  if(ret !=0)
    return NV_OPER_FAILED;
  //LOG("Success\n");
  return SUCCESS;
}

uint8 osal_snv_compact( uint8 threshold )
{
  return SUCCESS;

}

