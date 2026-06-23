#ifndef FSM_H
#define FSM_H

#include "main.h"

// Sistemin içinde bulunabileceği durumlar (States)
typedef enum {
    STATE_INIT,      // Başlangıç, değişkenlerin sıfırlanması
    STATE_RUNNING,   // Normal çalışma, Motor dönüyor
    STATE_FAULT,     // Hata algılandı (UART'tan S geldi), ACİL DURUŞ modu
    STATE_RECOVERY   // Butona basıldı, sistem kendini toparlıyor ve tekrar RUNNING'e geçecek
} SystemState_t;

// FSM fonksiyon prototipleri
void FSM_Init(void);
void FSM_Update(void);
void FSM_SetFaultState(void);
void FSM_ClearFaultState(void);

// Global state değişkenine dışarıdan erişmek için extern
extern SystemState_t currentState;

#endif // FSM_H
