################################################################################
# MRS Version: 1.9.2
# 自动生成的文件。不要编辑！
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Driver/BODY_HW.c \
../Driver/HW.c \
../Driver/LDR.c \
../Driver/USART.c \
../Driver/adc.c \
../Driver/adcx.c \
../Driver/dht11.c \
../Driver/esp8266.c \
../Driver/fen.c \
../Driver/key.c \
../Driver/lcd.c \
../Driver/led.c \
../Driver/mq135.c \
../Driver/stepmotor.c \
../Driver/timer.c 

OBJS += \
./Driver/BODY_HW.o \
./Driver/HW.o \
./Driver/LDR.o \
./Driver/USART.o \
./Driver/adc.o \
./Driver/adcx.o \
./Driver/dht11.o \
./Driver/esp8266.o \
./Driver/fen.o \
./Driver/key.o \
./Driver/lcd.o \
./Driver/led.o \
./Driver/mq135.o \
./Driver/stepmotor.o \
./Driver/timer.o 

C_DEPS += \
./Driver/BODY_HW.d \
./Driver/HW.d \
./Driver/LDR.d \
./Driver/USART.d \
./Driver/adc.d \
./Driver/adcx.d \
./Driver/dht11.d \
./Driver/esp8266.d \
./Driver/fen.d \
./Driver/key.d \
./Driver/lcd.d \
./Driver/led.d \
./Driver/mq135.d \
./Driver/stepmotor.d \
./Driver/timer.d 


# Each subdirectory must supply rules for building sources it contributes
Driver/%.o: ../Driver/%.c
	@	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized  -g -I"C:\Users\31302\Desktop\代码\LED2\LED\LED\Debug" -I"C:\Users\31302\Desktop\代码\LED2\LED\LED\Core" -I"C:\Users\31302\Desktop\代码\LED2\LED\LED\User" -I"C:\Users\31302\Desktop\代码\LED2\LED\LED\Peripheral\inc" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
	@	@

