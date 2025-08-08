################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/peripheral/ICM20948/ICM.c 

OBJS += \
./Core/peripheral/ICM20948/ICM.o 

C_DEPS += \
./Core/peripheral/ICM20948/ICM.d 


# Each subdirectory must supply rules for building sources it contributes
Core/peripheral/ICM20948/%.o Core/peripheral/ICM20948/%.su Core/peripheral/ICM20948/%.cyclo: ../Core/peripheral/ICM20948/%.c Core/peripheral/ICM20948/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../Core/peripheral -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Core/System -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-peripheral-2f-ICM20948

clean-Core-2f-peripheral-2f-ICM20948:
	-$(RM) ./Core/peripheral/ICM20948/ICM.cyclo ./Core/peripheral/ICM20948/ICM.d ./Core/peripheral/ICM20948/ICM.o ./Core/peripheral/ICM20948/ICM.su

.PHONY: clean-Core-2f-peripheral-2f-ICM20948

