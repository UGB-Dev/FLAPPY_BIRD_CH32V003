/*

    FLAPPY_BIRD.h

*/

#include "FLAPPY_BIRD.h"

Player Jugador;
Tube Obstaculo[N_Obstaculo];
uint8_t Cont=0, Cont_Pos=0, Colision=0, SCORE=0, UP_DOWN=0;
const uint8_t Pos_Obstaculo[] = {0, 20, 40};

const uint16_t Bird_UP[] = {
    11, 10, 0x00F8, 0x0104, 0x02E2, 0x0211, 0x0211, 0x0261, 0x0209, 0x0102, 0x00FC, 0x0070, 0x0020
};

const uint16_t Bird_DOWN[] = {
    11, 10, 0x00F8, 0x0104, 0x0272, 0x0281, 0x0281, 0x0261, 0x0209, 0x0102, 0x00FC, 0x0070, 0x0020
};

/***************************************************************
*   @fn FLAPPY_BIRD_Init
*   Inicializa los valores del juego y perifericos
****************************************************************/
void FLAPPY_BIRD_Init(void){
    /* INICIALIZACION DEl JUGADOR */
    Jugador = (Player){{15, 10} , {0, 1}, 4};

    /* INICIALIZACION DEL OBSTACULO */
    for (uint8_t i=0; i<N_Obstaculo; i++) {
        Obstaculo[i] = (Tube){{110, 0 }, {-2, 0}, 15, Pos_Obstaculo[i], 0};
    }

    /* CONFIGURACION DE PC0 COMO ENTRADA */
    GPIOC -> CFGLR &= ~(GPIO_CFGLR_CNF0 | GPIO_CFGLR_MODE0);
    GPIOC -> CFGLR |= GPIO_CFGLR_CNF0_1;
}

/***************************************************************
*   @fn FLAPPY_BIRD_Dibujar
*   Envia los datos al buffer para posteriormente enviarse al OLED
****************************************************************/
void FLAPPY_BIRD_Dibujar(void){
    /* CARGA EL CONTORNO EN BUFFER */
    OLED_Cuadrado(0, 0, Width-1, Height-1);
    
    /* REINICIA VARIABLES AL COLICIONAR */
    if (Colision == 1) {
        Colision = 0;
        Cont_Pos = 0;
        
        OLED_Print_Str(15,20,"FIN DEL JUEGO XD");
        OLED_Print_Str(15,40, "PUNTAJE: ");
        OLED_Print_Char(69,40,SCORE/100+'0');
        OLED_Print_Char(76,40,(SCORE%100)/10+'0');
        OLED_Print_Char(83,40,(SCORE%100)%10+'0');

        for (uint8_t i=0; i<N_Obstaculo; i++){
            Obstaculo[i].Activo = 0;
            Obstaculo[i].Posicion.X = 110;
        }

        Jugador.Posicion.Y = 10;
        Jugador.Velocidad.Y = 1;

        OLED_Print_Buffer(); 
        Delay_Ms(2500);
        SCORE = 0;
    }
    else {
        /* CARGA EL SPRITE DEL AVE EN BUFFER */
        if (UP_DOWN == 1) {
            OLED_Print_Sprite(Jugador.Posicion.X-5, Jugador.Posicion.Y-4, Bird_UP);
        }
        else {
            OLED_Print_Sprite(Jugador.Posicion.X-5, Jugador.Posicion.Y-4, Bird_DOWN);
        }
        
        /* CARGA EL OBSTACULO EN BUFFER */ 
        for (uint8_t i=0; i<N_Obstaculo; i++){
            if ( Obstaculo[i].Activo == 1) {
                OLED_Cuadrado(Obstaculo[i].Posicion.X, 31+(31-Obstaculo[i].L-8), 10, 32-8+(31-Obstaculo[i].L));
                OLED_Cuadrado(Obstaculo[i].Posicion.X, 0, 10, (31- Obstaculo[i].L -8) + 1 );
            }
        }
    }

    OLED_Print_Buffer(); // Envia el buffer hacia el OLED
    OLED_Clear(); // Borra el contenido del buffer
}

/***************************************************************
*   @fn FLAPPY_BIRD_Actualizar_Var
*   Actualiza las posiciones del ave asi como los obstaculos
****************************************************************/
void FLAPPY_BIRD_Actualizar_Var(void){
    /* ACTUALIZA LA POSICION (X,Y) DEL JUGADOR DE ACUERDO AL VECTOR VELOCIDAD */
    Jugador.Posicion.Y += Jugador.Velocidad.Y; 

    FLAPPY_BIRD_Gen_Obstaculo();
    FLAPPY_BIRD_Colision_Borde();
    
    /* ACTUALIZA LA POSICION (X,Y) DEL OBSTACULO DE ACUERDO AL VECTOR VELOCIDAD */
    for (uint8_t i=0; i<N_Obstaculo; i++){
        if (Obstaculo[i].Activo == 1) { Obstaculo[i].Posicion.X += Obstaculo[i].Velocidad.X; }
    }

    /* REINICIA EL VALOR X DEL OBSTACULO Y SE GENERA LA LONGUTUD ALEATORIA DEL TUBO */
    for (uint8_t i=0; i<N_Obstaculo; i++) {
        if (Obstaculo[i].Activo == 1) {
            if (Obstaculo[i].Posicion.X < 0) {
                srand(20 + Cont++ );
                Obstaculo[i].L = 10 + rand() % 21 -8;  
                Obstaculo[i].Posicion.X = 127;
            }
        }
    }

    FLAPPY_BIRD_Colision_Ave_Obstaculo();

    /* ACTUALIZA EL VECTOR VELOCIDAD EN "Y" DE ACUERDO A LA GRAVEDAD */
    Jugador.Velocidad.Y += (Masa * Gravedad) + Friccion;

    /* INTERACCION CON EL AVE */
    if (GPIOC -> INDR & GPIO_INDR_IDR0) { 
        Jugador.Velocidad.Y = -((Masa * Gravedad) + 1);
        UP_DOWN = 1; 
    }
    else { UP_DOWN = 0; }
        
        /*if (VEL_Y >= 0 && Y >= 57.00) {
            //Y = 58;
            Gravedad=0;
            Resistencia=0;
            VEL_Y=0;
            VEL_X=0;
        } */     
}

/***************************************************************
*   @fn FLAPPY_BIRD_Gen_Obstaculo
*   Genera los obstaculos con una separcion especifica, se usa cada vez
*   que reinicia el juego o que el jugador perdio 
****************************************************************/
void FLAPPY_BIRD_Gen_Obstaculo(void){
    if (Cont_Pos<121) {
        for (uint8_t i=0; i<N_Obstaculo; i++){
            if (Cont_Pos == Obstaculo[i].ID && Obstaculo[i].Activo == 0) {
                Obstaculo[i].Posicion.X = 110;
                Obstaculo[i].Activo = 1;
            } 
        }
        Cont_Pos++;
    }
}

/***************************************************************
*   @fn FLAPPY_BIRD_Colision_Borde
*   Determina si el ave esta fuera de los limites del contorno en el eje Y 
****************************************************************/
void FLAPPY_BIRD_Colision_Borde(void){
    /* COLISION EN BORDES DEL EJE Y */
    if (Jugador.Posicion.Y > 57.0) { Jugador.Posicion.Y = 57; }
    else if(Jugador.Posicion.Y < 6.0){ Jugador.Posicion.Y = 6; }
}

/***************************************************************
*   @fn FLAPPY_BIRD_Colision_Ave_Obstaculo
*   Determina si el ave ha colisionado con el obstaculo o que el ave 
*   paso con exito para inscrementar el puntaje 
****************************************************************/
void FLAPPY_BIRD_Colision_Ave_Obstaculo(void){
    for (uint8_t i=0; i<N_Obstaculo; i++){
        /* DETERMINA LA COLISION EN EL CONTORNO DE LOS OBSTACULOS */
        if ((Jugador.Posicion.X + Jugador.R) >= Obstaculo[i].Posicion.X ) {
            if (((Jugador.Posicion.Y+ Jugador.R)>=(32-8+(31-Obstaculo[i].L))) || ((Jugador.Posicion.Y- Jugador.R)<= (32-Obstaculo[i].L)-8 ) ) {
                Colision  = 1;
            }
        }
        /* DETERMINA SI EL AVE PASO EL OBSTACULO */
        if (((Obstaculo[i].Posicion.X+Obstaculo[i].L) <= Jugador.Posicion.X) ) {
            SCORE++;
        }
    }
}