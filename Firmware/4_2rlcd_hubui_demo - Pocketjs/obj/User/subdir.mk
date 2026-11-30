################################################################################
# MRS Version: 3.1.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User/main.c 

C_DEPS += \
./User/main.d 

OBJS += \
./User/main.o 

DIR_OBJS += \
./User/*.o \

DIR_DEPS += \
./User/*.d \

DIR_EXPANDS += \
./User/*.253r.expand \


# Each subdirectory must supply rules for building sources it contributes
User/%.o: ../User/%.c $(FLAGS_C_FILE)
	@	riscv-wch-elf-gcc -march=rv32imc_zba_zbb_zbc_zbs_xw -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common --param=highcode-gen-section-name=1 -g -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo - Pocketjs/Board/Peripheral/inc" -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo - Pocketjs/Board/Core" -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo - Pocketjs/User" -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo - Pocketjs/Rlcd" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

