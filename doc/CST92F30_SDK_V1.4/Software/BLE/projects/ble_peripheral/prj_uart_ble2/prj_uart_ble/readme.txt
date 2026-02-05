使用说明：
1.GPIO15作为中断唤醒引脚，下降沿唤醒设备， 当 MCU 需要发送串口数据给 BT 芯片时， 需要先将该引脚拉低， 唤醒 BT 芯片
2.当GPIO15持续保持低电平，设备一直处于唤醒状态，GPIO15拉高后进入低功耗模式；
3.GPIO14作为蓝牙连接状态引脚， 当蓝牙连接时， 该引脚会拉低， 当蓝牙未连接时，该引脚会拉高。 该引脚可与 MCU 的 GPIO 引脚连接， 用于通知 MCU 获取连接状态

实例说明：
    1.在应用任务初始化时初始化UART和唤醒引脚配置：
    sample_uart_init();
    2.GPIO15拉低后启动用户定时器：
    VOID osal_start_timerEx( simpleBLEPeripheral_TaskID, USR_TEST_TIMER1_EVT, 30);
    3.用户定时器回调函数中检测GPIO15状态，判断是否退出休眠。
    4.串口服务FFF0有两个characteristic，FFF1接收串口数据并notify出来，FFF2可以写入数据并发到串口
    5.串口接收回调uart_evt_hdl处理串口接收到的数据，Data_uart_to_BLE_send将串口数据分成20个字节一帧调用bleuart_Notify进行发送
    5.on_bleuartServiceEvt作为串口服务的回调函数，当FFF2characteristic写入数据时将数据发送到串口


