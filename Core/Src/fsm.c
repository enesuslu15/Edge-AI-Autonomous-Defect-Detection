#include "fsm.h"
#include "motor.h"
#include "i2c-lcd.h"

SystemState_t currentState = STATE_INIT;

void FSM_Init(void) {
    // LCD Başlat
    lcd_init();
    lcd_clear();
    lcd_put_cur(0, 0);
    lcd_send_string("Sistem Basliyor");
    HAL_Delay(1000);
    
    // Başlangıç modunda motor durdurulur
    Motor_Stop();
    
    // Güvenli başlatma: sistem hazır, RUNNING'e geç
    currentState = STATE_RUNNING;
    
    lcd_clear();
    lcd_put_cur(0, 0);
    lcd_send_string("SISTEM CALISIYOR");
    lcd_put_cur(1, 0);
    lcd_send_string("Hatasiz Uretim  ");
}

void FSM_Update(void) {
    switch (currentState) {
        case STATE_INIT:
            FSM_Init();
            break;
            
        case STATE_RUNNING:
            Motor_SetDirection(1); // İleri dön
            Motor_SetSpeed(80);    // %80 Hız
            
            // LED - Yeşil(PA8) Yansın, Kırmızı(PA9) Dönsün, Buzzer(PA10) Sussun
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, GPIO_PIN_RESET);
            break;
            
        case STATE_FAULT:
            // HATA geldi! Yumuşak duruş başlat.
            Motor_SoftStop();
            
            // LED - Kırmızı Yansın, Yeşil Dönsün, Buzzer Ötsün
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, GPIO_PIN_SET);
            
            // Ekrana HATA yazısı
            lcd_put_cur(0, 0);
            lcd_send_string("! HATA TESPITI !");
            lcd_put_cur(1, 0);
            lcd_send_string("ACIL DURUS YAPTI");
            
            break;
            
        case STATE_RECOVERY:
            // Operatör hatalı ürünü aldı, butona bastı.
            // Buzzer susturulur
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, GPIO_PIN_RESET);
            
            lcd_clear();
            lcd_put_cur(0, 0);
            lcd_send_string("SISTEM CALISIYOR");
            lcd_put_cur(1, 0);
            lcd_send_string("Hatasiz Uretim  ");
            
            currentState = STATE_RUNNING;
            break;
            
        default:
            currentState = STATE_INIT;
            break;
    }
}

// UART'tan kesme gelince ("S" karakteri okununca) bu fonksiyon çağırılır.
void FSM_SetFaultState(void) {
    if (currentState == STATE_RUNNING) {
        currentState = STATE_FAULT;
    }
}

// Buton kesmesi gelince (Operatör onayı) bu fonksiyon çağırılır.
void FSM_ClearFaultState(void) {
    if (currentState == STATE_FAULT) {
        currentState = STATE_RECOVERY;
    }
}
