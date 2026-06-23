#ifndef I2C_LCD_H
#define I2C_LCD_H

#include "main.h"

void lcd_init(void);   // lcd başlatma
void lcd_send_cmd(char cmd);  // komut gönderme
void lcd_send_data(char data);  // veri gönderme
void lcd_send_string(char *str);  // string (metin) gönderme
void lcd_put_cur(int row, int col);  // imleci istediğin satır ve sütuna taşıma
void lcd_clear(void); // ekranı temizleme

#endif
