################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/System/Serial/SerialCOM.c 

OBJS += \
./Core/System/Serial/SerialCOM.o 

C_DEPS += \
./Core/System/Serial/SerialCOM.d 


# Each subdirectory must supply rules for building sources it contributes
Core/System/Serial/%.o Core/System/Serial/%.su Core/System/Serial/%.cyclo: ../Core/System/Serial/%.c Core/System/Serial/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../Core/peripheral -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Core/System -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-System-2f-Serial

clean-Core-2f-System-2f-Serial:
	-$(RM) ./Core/System/Serial/SerialCOM.cyclo ./Core/System/Serial/SerialCOM.d ./Core/System/Serial/SerialCOM.o ./Core/System/Serial/SerialCOM.su

.PHONY: clean-Core-2f-System-2f-Serial

