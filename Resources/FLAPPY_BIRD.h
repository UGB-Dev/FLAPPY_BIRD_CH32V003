/*

    FLAPPY_BIRD.h

*/

#ifndef __FLAPPY_BIRD_H__
#define __FLAPPY_BIRD_H__

#ifdef __cplusplus
 extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include "ADC.h"
#include "OLED_SSD1306.h"

#define Width 128
#define Height 64
#define N_Obstaculo 3

#define Masa 0.2 
#define Gravedad 9.81
#define Friccion 0.05

typedef struct {
    float X;
    float Y;
}Position;

typedef struct{
    Position Posicion;
    Position Velocidad;
    uint8_t R;
}Player;

typedef struct{
    Position Posicion; 
    Position Velocidad;
    uint8_t L;
    uint8_t ID;
    uint8_t Activo;
}Tube;

extern uint8_t Cont, Cont_Pos, Colision, SCORE, UP_DOWN;
extern const uint8_t Pos_Obstaculo[];
extern const uint16_t Bird_UP[];
extern const uint16_t Bird_DOWN[];

void FLAPPY_BIRD_Init(void);
void FLAPPY_BIRD_Dibujar(void);
void FLAPPY_BIRD_Actualizar_Var(void);
void FLAPPY_BIRD_Gen_Obstaculo(void);
void FLAPPY_BIRD_Colision_Borde(void);
void FLAPPY_BIRD_Colision_Ave_Obstaculo(void);

#ifdef __cplusplus
 }
#endif //__FLAPPY_BIRD_H__
#endif