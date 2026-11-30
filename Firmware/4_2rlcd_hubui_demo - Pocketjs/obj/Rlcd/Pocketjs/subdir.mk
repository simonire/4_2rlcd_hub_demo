################################################################################
# MRS Version: 3.1.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Rlcd/Pocketjs/pocket_port.c \
../Rlcd/Pocketjs/rlcd_demo.c \
../Rlcd/Pocketjs/rlcd_font_bitmap.c 

C_DEPS += \
./Rlcd/Pocketjs/pocket_port.d \
./Rlcd/Pocketjs/rlcd_demo.d \
./Rlcd/Pocketjs/rlcd_font_bitmap.d 

OBJS += \
./Rlcd/Pocketjs/pocket_port.o \
./Rlcd/Pocketjs/rlcd_demo.o \
./Rlcd/Pocketjs/rlcd_font_bitmap.o 

DIR_OBJS += \
./Rlcd/Pocketjs/*.o \

DIR_DEPS += \
./Rlcd/Pocketjs/*.d \

DIR_EXPANDS += \
./Rlcd/Pocketjs/*.253r.expand \


# Each subdirectory must supply rules for building sources it contributes
Rlcd/Pocketjs/%.o: ../Rlcd/Pocketjs/%.c $(FLAGS_C_FILE)
	@	riscv-wch-elf-gcc -march=rv32imc_zba_zbb_zbc_zbs_xw -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common --param=highcode-gen-section-name=1 -g -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo - Pocketjs/Board/Peripheral/inc" -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo - Pocketjs/Board/Core" -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo - Pocketjs/User" -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo - Pocketjs/Rlcd" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

