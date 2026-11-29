################################################################################
# MRS Version: 3.1.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Rlcd/board_touch_reserved.c \
../Rlcd/rlcd_demo.c \
../Rlcd/rlcd_font.c \
../Rlcd/rlcd_font_alibaba.c \
../Rlcd/rlcd_small_font.c \
../Rlcd/st7305.c 

C_DEPS += \
./Rlcd/board_touch_reserved.d \
./Rlcd/rlcd_demo.d \
./Rlcd/rlcd_font.d \
./Rlcd/rlcd_font_alibaba.d \
./Rlcd/rlcd_small_font.d \
./Rlcd/st7305.d 

OBJS += \
./Rlcd/board_touch_reserved.o \
./Rlcd/rlcd_demo.o \
./Rlcd/rlcd_font.o \
./Rlcd/rlcd_font_alibaba.o \
./Rlcd/rlcd_small_font.o \
./Rlcd/st7305.o 

DIR_OBJS += \
./Rlcd/*.o \

DIR_DEPS += \
./Rlcd/*.d \

DIR_EXPANDS += \
./Rlcd/*.253r.expand \


# Each subdirectory must supply rules for building sources it contributes
Rlcd/%.o: ../Rlcd/%.c $(FLAGS_C_FILE)
	@	riscv-wch-elf-gcc -march=rv32imc_zba_zbb_zbc_zbs_xw -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common --param=highcode-gen-section-name=1 -g -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo/Board/Peripheral/inc" -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo/Board/Core" -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo/User" -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo/Rlcd" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

