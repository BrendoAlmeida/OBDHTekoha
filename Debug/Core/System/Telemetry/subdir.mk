################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/System/Telemetry/Telemetry.c 

OBJS += \
./Core/System/Telemetry/Telemetry.o 

C_DEPS += \
./Core/System/Telemetry/Telemetry.d 


# Each subdirectory must supply rules for building sources it contributes
Core/System/Telemetry/%.o Core/System/Telemetry/%.su Core/System/Telemetry/%.cyclo: ../Core/System/Telemetry/%.c Core/System/Telemetry/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../Core/peripheral -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Core/System -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-System-2f-Telemetry

clean-Core-2f-System-2f-Telemetry:
	-$(RM) ./Core/System/Telemetry/Telemetry.cyclo ./Core/System/Telemetry/Telemetry.d ./Core/System/Telemetry/Telemetry.o ./Core/System/Telemetry/Telemetry.su

.PHONY: clean-Core-2f-System-2f-Telemetry

