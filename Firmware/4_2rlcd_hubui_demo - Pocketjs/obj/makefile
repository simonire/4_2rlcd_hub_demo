################################################################################
# MRS Version: 3.1.0
# Automatically-generated file. Do not edit!
################################################################################
-include ../makefile.init

RM := rm -rf
FLAGS_C :=  -march=rv32imc_zba_zbb_zbc_zbs_xw -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common --param=highcode-gen-section-name=1 -g -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo - Pocketjs/Board/Peripheral/inc" -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo - Pocketjs/Board/Core" -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo - Pocketjs/User" -I"d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo - Pocketjs/Rlcd" -std=gnu99
FLAGS_C_FILE := .compile_c_flags

FLAGS_CPP :=  -march=rv32imc_zba_zbb_zbc_zbs_xw -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common --param=highcode-gen-section-name=1 -g -std=gnu++11 -fabi-version=0
FLAGS_CPP_FILE := .compile_cpp_flags

FLAGS_ASM :=  -march=rv32imc_zba_zbb_zbc_zbs_xw -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common --param=highcode-gen-section-name=1 -g -x assembler-with-cpp
FLAGS_ASM_FILE := .compile_asm_flags

FLAGS_LD:=  -march=rv32imc_zba_zbb_zbc_zbs_xw -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common --param=highcode-gen-section-name=1 -g -T "d:\Studio\高速数据屏幕总线\61-Github\4_2rlcd_hub_demo\Firmware\4_2rlcd_hubui_demo - Pocketjs\Board\Ld\Link.ld" -nostartfiles -Xlinker --gc-sections -L"d:\Studio\高速数据屏幕总线\61-Github\4_2rlcd_hub_demo\Firmware\4_2rlcd_hubui_demo - Pocketjs\Rlcd\Pocketjs\lib" -L"d:\Studio\高速数据屏幕总线\61-Github\4_2rlcd_hub_demo\Firmware\4_2rlcd_hubui_demo - Pocketjs" -L"d:\Studio\高速数据屏幕总线\61-Github\4_2rlcd_hub_demo\Firmware\4_2rlcd_hubui_demo - Pocketjs\Board\Peripheral" -Xlinker --print-memory-usage -Wl,-Map,"4_2rlcd_hubui_demo.map" --specs=nano.specs --specs=nosys.specs
FLAGS_LD_FILE := .ld_flags

$(FLAGS_C_FILE): FORCE
	@echo '$(FLAGS_C)' | cmp -s - $@ || echo '$(FLAGS_C)' > $@
$(FLAGS_CPP_FILE): FORCE
	@echo '$(FLAGS_CPP)' | cmp -s - $@ || echo '$(FLAGS_CPP)' > $@
$(FLAGS_ASM_FILE): FORCE
	@echo '$(FLAGS_ASM)' | cmp -s - $@ || echo '$(FLAGS_ASM)' > $@
$(FLAGS_LD_FILE): FORCE
	@echo '$(FLAGS_LD)' | cmp -s - $@ || echo '$(FLAGS_LD)' > $@
.PHONY: FORCE
FORCE:

# All of the sources participating in the build are defined here
-include sources.mk
-include User/subdir.mk
-include Rlcd/Pocketjs/subdir.mk
-include Rlcd/subdir.mk
-include Board/Startup/subdir.mk
-include Board/Peripheral/src/subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(ASM_UPPER_DEPS)),)
-include $(ASM_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

SOURCES_LIST := .sources_list
$(SOURCES_LIST): FORCE
	@echo '$(C_SRCS) $(CPP_SRCS) $(S_UPPER_SRCS)' | tr ' ' '\n' | sort > $@.tmp
	@cmp -s $@.tmp $@ || mv $@.tmp $@
	@rm -f $@.tmp

LD_SCRIPTS := d:/Studio/高速数据屏幕总线/61-Github/4_2rlcd_hub_demo/Firmware/4_2rlcd_hubui_demo\ -\ Pocketjs/Board/Ld/Link.ld

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH += \
4_2rlcd_hubui_demo.hex \

SECONDARY_LIST += \
4_2rlcd_hubui_demo.lst \

SECONDARY_SIZE += \
4_2rlcd_hubui_demo.siz \


# All Target
all: 
	$(MAKE) --no-print-directory main-build 

main-build: 4_2rlcd_hubui_demo.elf secondary-outputs

# Tool invocations
4_2rlcd_hubui_demo.elf: $(OBJS) $(USER_OBJS_ESCAPE) $(SOURCES_LIST) $(FLAGS_LD_FILE) $(LD_SCRIPTS)
	@	riscv-wch-elf-gcc -march=rv32imc_zba_zbb_zbc_zbs_xw -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common --param=highcode-gen-section-name=1 -g -T "d:\Studio\高速数据屏幕总线\61-Github\4_2rlcd_hub_demo\Firmware\4_2rlcd_hubui_demo - Pocketjs\Board\Ld\Link.ld" -nostartfiles -Xlinker --gc-sections -L"d:\Studio\高速数据屏幕总线\61-Github\4_2rlcd_hub_demo\Firmware\4_2rlcd_hubui_demo - Pocketjs\Rlcd\Pocketjs\lib" -L"d:\Studio\高速数据屏幕总线\61-Github\4_2rlcd_hub_demo\Firmware\4_2rlcd_hubui_demo - Pocketjs" -L"d:\Studio\高速数据屏幕总线\61-Github\4_2rlcd_hub_demo\Firmware\4_2rlcd_hubui_demo - Pocketjs\Board\Peripheral" -Xlinker --print-memory-usage -Wl,-Map,"4_2rlcd_hubui_demo.map" --specs=nano.specs --specs=nosys.specs -o "4_2rlcd_hubui_demo.elf" $(OBJS) $(LIBS)
4_2rlcd_hubui_demo.hex: 4_2rlcd_hubui_demo.elf
	@	riscv-wch-elf-objcopy -O ihex "4_2rlcd_hubui_demo.elf" "4_2rlcd_hubui_demo.hex"
4_2rlcd_hubui_demo.lst: 4_2rlcd_hubui_demo.elf
	@	riscv-wch-elf-objdump --source --all-headers --demangle -M xw --line-numbers --wide "4_2rlcd_hubui_demo.elf" > "4_2rlcd_hubui_demo.lst"
4_2rlcd_hubui_demo.siz: 4_2rlcd_hubui_demo.elf
	riscv-wch-elf-size --format=berkeley "4_2rlcd_hubui_demo.elf"

# Other Targets
clean:
	-$(RM) $(DIR_OBJS) $(SECONDARY_FLASH)$(SECONDARY_LIST)$(SECONDARY_SIZE) 4_2rlcd_hubui_demo.elf
	-$(RM) $(DIR_EXPANDS) $(CALLGRAPH_DOT)
	-$(RM) $(DIR_DEPS)
	-$(RM) $(FLAGS_C_FILE) $(FLAGS_CPP_FILE) $(FLAGS_ASM_FILE) $(FLAGS_LD_FILE) $(SOURCES_LIST)
secondary-outputs: $(SECONDARY_FLASH) $(SECONDARY_LIST) $(SECONDARY_SIZE)

.PHONY: all clean dependents

-include ../makefile.targets