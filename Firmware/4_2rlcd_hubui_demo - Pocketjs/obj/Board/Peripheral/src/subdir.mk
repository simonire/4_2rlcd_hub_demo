################################################################################
# MRS Version: 3.1.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Board/Peripheral/src/CH58x_adc.c \
../Board/Peripheral/src/CH58x_clk.c \
../Board/Peripheral/src/CH58x_flash.c \
../Board/Peripheral/src/CH58x_gpio.c \
../Board/Peripheral/src/CH58x_i2c.c \
../Board/Peripheral/src/CH58x_lcd.c \
../Board/Peripheral/src/CH58x_pwm.c \
../Board/Peripheral/src/CH58x_pwr.c \
../Board/Peripheral/src/CH58x_spi0.c \
../Board/Peripheral/src/CH58x_spi1.c \
../Board/Peripheral/src/CH58x_sys.c \
../Board/Peripheral/src/CH58x_timer0.c \
../Board/Peripheral/src/CH58x_timer1.c \
../Board/Peripheral/src/CH58x_timer2.c \
../Board/Peripheral/src/CH58x_timer3.c \
../Board/Peripheral/src/CH58x_uart0.c \
../Board/Peripheral/src/CH58x_uart1.c \
../Board/Peripheral/src/CH58x_uart2.c \
../Board/Peripheral/src/CH58x_uart3.c \
../Board/Peripheral/src/CH58x_usbdev.c \
../Board/Peripheral/src/CH58x_usbhostBase.c \
../Board/Peripheral/src/CH58x_usbhostClass.c 

C_DEPS += \
./Board/Peripheral/src/CH58x_adc.d \
./Board/Peripheral/src/CH58x_clk.d \
./Board/Peripheral/src/CH58x_flash.d \
./Board/Peripheral/src/CH58x_gpio.d \
./Board/Peripheral/src/CH58x_i2c.d \
./Board/Peripheral/src/CH58x_lcd.d \
./Board/Peripheral/src/CH58x_pwm.d \
./Board/Peripheral/src/CH58x_pwr.d \
./Board/Peripheral/src/CH58x_spi0.d \
./Board/Peripheral/src/CH58x_spi1.d \
./Board/Peripheral/src/CH58x_sys.d \
./Board/Peripheral/src/CH58x_timer0.d \
./Board/Peripheral/src/CH58x_timer1.d \
./Board/Peripheral/src/CH58x_timer2.d \
./Board/Peripheral/src/CH58x_timer3.d \
./Board/Peripheral/src/CH58x_uart0.d \
./Board/Peripheral/src/CH58x_uart1.d \
./Board/Peripheral/src/CH58x_uart2.d \
./Board/Peripheral/src/CH58x_uart3.d \
./Board/Peripheral/src/CH58x_usbdev.d \
./Board/Peripheral/src/CH58x_usbhostBase.d \
./Board/Peripheral/src/CH58x_usbhostClass.d 

OBJS += \
./Board/Peripheral/src/CH58x_adc.o \
./Board/Peripheral/src/CH58x_clk.o \
./Board/Peripheral/src/CH58x_flash.o \
./Board/Peripheral/src/CH58x_gpio.o \
./Board/Peripheral/src/CH58x_i2c.o \
./Board/Peripheral/src/CH58x_lcd.o \
./Board/Peripheral/src/CH58x_pwm.o \
./Board/Peripheral/src/CH58x_pwr.o \
./Board/Peripheral/src/CH58x_spi0.o \
./Board/Peripheral/src/CH58x_spi1.o \
./Board/Peripheral/src/CH58x_sys.o \
./Board/Peripheral/src/CH58x_timer0.o \
./Board/Peripheral/src/CH58x_timer1.o \
./Board/Peripheral/src/CH58x_timer2.o \
./Board/Peripheral/src/CH58x_timer3.o \
./Board/Peripheral/src/CH58x_uart0.o \
./Board/Peripheral/src/CH58x_uart1.o \
./Board/Peripheral/src/CH58x_uart2.o \
./Board/Peripheral/src/CH58x_uart3.o \
./Board/Peripheral/src/CH58x_usbdev.o \
./Board/Peripheral/src/CH58x_usbhostBase.o \
./Board/Peripheral/src/CH58x_usbhostClass.o 

DIR_OBJS += \
./Board/Peripheral/src/*.o \

DIR_DEPS += \
./Board/Peripheral/src/*.d \

DIR_EXPANDS += \
./Board/Peripheral/src/*.253r.expand \


# Each subdirectory must supply rules for building sources it contributes
Board/Peripheral/src/%.o: ../Board/Peripheral/src/%.c $(FLAGS_C_FILE)
	@	riscv-wch-elf-gcc -march=rv32imc_zba_zbb_zbc_zbs_xw -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common --param=highcode-gen-section-name=1 -g -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo - Pocketjs/Board/Peripheral/inc" -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo - Pocketjs/Board/Core" -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo - Pocketjs/User" -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo - Pocketjs/Rlcd" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

