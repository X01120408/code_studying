################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../MODULE/M3508.c \
../MODULE/SMC.c 

C_DEPS += \
./MODULE/M3508.d \
./MODULE/SMC.d 

OBJS += \
./MODULE/M3508.o \
./MODULE/SMC.o 


# Each subdirectory must supply rules for building sources it contributes
MODULE/%.o MODULE/%.su MODULE/%.cyclo: ../MODULE/%.c MODULE/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../Core/Inc -I/home/xyh/stm32project/SMC/MODULE -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"H:/cubeide_project/SMC/MODULE" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-MODULE

clean-MODULE:
	-$(RM) ./MODULE/M3508.cyclo ./MODULE/M3508.d ./MODULE/M3508.o ./MODULE/M3508.su ./MODULE/SMC.cyclo ./MODULE/SMC.d ./MODULE/SMC.o ./MODULE/SMC.su

.PHONY: clean-MODULE

