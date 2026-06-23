#include "motor.h"

// TIM3 kullanılacak
extern TIM_HandleTypeDef htim3;

// Mevcut Hız %
static uint8_t current_speed = 0;

void Motor_Init(void) {
    // 1. Timer PWM sinyalini donanımsal olarak başlat
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
    
    // 2. Motorun yönünü "İleri" olarak ayarla
    Motor_SetDirection(1);

    // 3. 9V pil için ideal başlangıç hızı olan %60 (PWM: 600) ile başlat
    Motor_SetSpeed(60);
}

void Motor_SetSpeed(uint8_t speed_percent) {
    // Güvenlik: Hız %100'ü aşamaz
    if (speed_percent > 100) speed_percent = 100;
    
    current_speed = speed_percent;
    
    // PWM periyodumuz 1000 (ARR = 999) olduğu için yüzdeyi 10 ile çarpıyoruz
    uint16_t pulse = (uint16_t)(speed_percent * 10);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, pulse);
}

void Motor_SetDirection(uint8_t forward) {
    if(forward) {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET);   // IN1 (PA7) = 1
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET); // IN2 (PB6) = 0
    } else {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET); // IN1 (PA7) = 0
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);   // IN2 (PB6) = 1
    }
}

void Motor_Stop(void) {
    Motor_SetSpeed(0);
    // Motoru tamamen serbest bırakmak (frenlemek) için IN1 ve IN2'yi 0 yapıyoruz
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);
}

// Yumuşak Duruş (Soft-Stop) - Endüstriyel E-Stop Simülasyonu
void Motor_SoftStop(void) {
    while (current_speed > 0) {
        current_speed--;
        Motor_SetSpeed(current_speed);
        HAL_Delay(5); // Her %1 düşüş için 5ms bekle (Toplam ~0.5 saniye)
    }
    Motor_Stop(); 
}
