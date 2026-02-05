;******************************************************************************
;
;  Copyright (C), 2018, CHIPSEA Co., Ltd.
;
;******************************************************************************
; * @file     startup_cst92f30.s
; * @brief    CMSIS Core Device Startup File for
; *           CST92F30 Device Series
; * @version  V1.00
; * @date     2018.08.13
; *
; * @note
; *
; ******************************************************************************/
;/* Copyright (c) 2011 - 2012 ARM LIMITED
;
;   All rights reserved.
;   Redistribution and use in source and binary forms, with or without
;   modification, are permitted provided that the following conditions are met:
;   - Redistributions of source code must retain the above copyright
;     notice, this list of conditions and the following disclaimer.
;   - Redistributions in binary form must reproduce the above copyright
;     notice, this list of conditions and the following disclaimer in the
;     documentation and/or other materials provided with the distribution.
;   - Neither the name of ARM nor the names of its contributors may be used
;     to endorse or promote products derived from this software without
;     specific prior written permission.
;   *
;   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
;   AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
;   IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
;   ARE DISCLAIMED. IN NO EVENT SHALL COPYRIGHT HOLDERS AND CONTRIBUTORS BE
;   LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
;   CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
;   SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
;   INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
;   CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
;   ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
;   POSSIBILITY OF SUCH DAMAGE.
;   ---------------------------------------------------------------------------*/
;/*
;//-------- <<< Use Configuration Wizard in Context Menu >>> ------------------
;*/


; <h> Stack Configuration
;   <o> Stack Size (in Bytes) <0x0-0xFFFFFFFF:8>
; </h>

Stack_Size      EQU     0x00000400

                AREA    STACK, NOINIT, READWRITE, ALIGN=3
Stack_Mem       SPACE   Stack_Size
__initial_sp


; <h> Heap Configuration
;   <o>  Heap Size (in Bytes) <0x0-0xFFFFFFFF:8>
; </h>

Heap_Size       EQU     0x00000100

                AREA    HEAP, NOINIT, READWRITE, ALIGN=3
__heap_base
Heap_Mem        SPACE   Heap_Size
__heap_limit


                PRESERVE8
                THUMB


; Vector Table Mapped to Address 0 at Reset

                AREA    RESET, DATA, READONLY
                EXPORT  __Vectors
                EXPORT  __Vectors_End
                EXPORT  __Vectors_Size

__Vectors       DCD     __initial_sp              ; Top of Stack
                DCD     Reset_Handler             ; Reset Handler
                ;DCD     NMI_Handler               ; NMI Handler
                ;DCD     HardFault_Handler         ; Hard Fault Handler
                ;DCD     0                         ; Reserved
                ;DCD     0                         ; Reserved
                ;DCD     0                         ; Reserved
                ;DCD     0                         ; Reserved
                ;DCD     0                         ; Reserved
                ;DCD     0                         ; Reserved
                ;DCD     0                         ; Reserved
                ;DCD     SVC_Handler               ; SVCall Handler
                ;DCD     0                         ; Reserved
                ;DCD     0                         ; Reserved
                ;DCD     0                         ; PendSV Handler
                ;DCD     0                         ; SysTick Handler

                ; External Interrupts
                ;DCD     0                         ;  0:  Reserved
                ;DCD     0                         ;  1:  Reserved
                ;DCD     0                         ;  2:  M0 Timer
                ;DCD     0                         ;  3:  M0 WDT
                ;DCD     0                         ;  4:  BLE
                ;DCD     0                         ;  5:  Keyscan
                ;DCD     0                         ;  6:  RTC
                ;DCD     0                         ;  7:  Reserved
                ;DCD     0                         ;  8:  Reserved
                ;DCD     0                         ;  9:  Reserved
                ;DCD     0                         ; 10:  Reserved
                ;DCD     0                         ; 11:  UART
                ;DCD     0                         ; 12:  I2C0
                ;DCD     0                         ; 13:  I2C1
                ;DCD     0                         ; 14:  SPI0
                ;DCD     0                         ; 15:  SPI1
                ;DCD     0                         ; 16:  GPIO
                ;DCD     0                         ; 17:  I2S
                ;DCD     0                         ; 18:  SPIF
                ;DCD     0                         ; 19:  DMAC_INTR      - combines both the DMAC_INTTC and DMAC_INTERR interrupt request signals.
                ;DCD     0                         ; 20:  DMAC_INTTC     - signals when a transfer has completed 
                ;DCD     0                         ; 21:  DMAC_INTERR    - signals when an error has occurred
                ;DCD     0                         ; 22:  Reserved
                ;DCD     0                         ; 23:  Reserved
                ;DCD     0                         ; 24:  Reserved
                ;DCD     0                         ; 25:  Reserved
                ;DCD     0                         ; 26:  Reserved
                ;DCD     0                         ; 27:  Reserved
                ;DCD     0                         ; 28:  AES
                ;DCD     0                         ; 29:  ADC
                ;DCD     0                         ; 30:  QDEC
                ;DCD     0                         ; 31:  RNG
__Vectors_End

__Vectors_Size  EQU     __Vectors_End - __Vectors

                AREA    |.text|, CODE, READONLY


; Reset Handler

Reset_Handler   PROC
                EXPORT  Reset_Handler             [WEAK]
                IMPORT  SystemInit
                IMPORT  __main
                    
                LDR     R0, =SystemInit
                BLX     R0
                LDR     R0, =__main
                BX      R0
                ENDP


; Dummy Exception Handlers (infinite loops which can be modified)

;NMI_Handler     PROC
;                EXPORT  NMI_Handler               [WEAK]
;                B       .
;                ENDP
;HardFault_Handler	PROC
;                EXPORT  HardFault_Handler         [WEAK]
;                B       .
;                ENDP
;SVC_Handler     PROC
;                EXPORT  SVC_Handler               [WEAK]
;                B       .
;                ENDP
;PendSV_Handler  PROC
;                EXPORT  PendSV_Handler            [WEAK]
;                B       .
;                ENDP
;SysTick_Handler PROC
;                EXPORT  SysTick_Handler           [WEAK]
;                B       .
;                ENDP

                ALIGN


; User Initial Stack & Heap

                IF      :DEF:__MICROLIB

                EXPORT  __initial_sp
                EXPORT  __heap_base
                EXPORT  __heap_limit

                ELSE

                IMPORT  __use_two_region_memory
                EXPORT  __user_initial_stackheap

__user_initial_stackheap PROC
                LDR     R0, =  Heap_Mem
                LDR     R1, =(Stack_Mem + Stack_Size)
                LDR     R2, = (Heap_Mem +  Heap_Size)
                LDR     R3, = Stack_Mem
                BX      LR
                ENDP

                ALIGN

                ENDIF


                END
