################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/peripheral/ServoMotor/ServoMotor.c 

OBJS += \
./Core/peripheral/ServoMotor/ServoMotor.o 

C_DEPS += \
./Core/peripheral/ServoMotor/ServoMotor.d 


# Each subdirectory must supply rules for building sources it contributes
Core/peripheral/ServoMotor/%.o Core/peripheral/ServoMotor/%.su Core/peripheral/ServoMotor/%.cyclo: ../Core/peripheral/ServoMotor/%.c Core/peripheral/ServoMotor/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../Core/peripheral -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Core/System -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-peripheral-2f-ServoMotor

clean-Core-2f-peripheral-2f-ServoMotor:
	-$(RM) ./Core/peripheral/ServoMotor/ServoMotor.cyclo ./Core/peripheral/ServoMotor/ServoMotor.d ./Core/peripheral/ServoMotor/ServoMotor.o ./Core/peripheral/ServoMotor/ServoMotor.su

.PHONY: clean-Core-2f-peripheral-2f-ServoMotor

