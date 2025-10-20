/********************************** (C) COPYRIGHT *******************************
 * File Name          : main.c
 * Author             : UGB_Dev
 * Version            : V1.0.0
 * Date               : 2025/10/16
 * Description        : Flappy Bird.
 *********************************************************************************/

#include "debug.h"
#include "I2C_SOFTWARE.h"
#include "OLED_SSD1306.h"
#include "FLAPPY_BIRD.h"

int main(void){
    Delay_Init();
    I2C_SOFT_Init(200000); // I2C a 100 Kb/s
    Delay_Ms(1000);
    OLED_Init();
    OLED_Clear();
    OLED_Print_Buffer();
    FLAPPY_BIRD_Init();

    while(1){
        FLAPPY_BIRD_Actualizar_Var();
        FLAPPY_BIRD_Dibujar();
    }
}