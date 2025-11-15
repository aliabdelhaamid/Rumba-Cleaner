#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "simula.h"

typedef struct{
  int x, y;
}coord;

int posx = 1, posy = 1; //posicion de la base
float angle; // angle pa cambiar la direccio de la roomba

void iniciar(){
  char algo;

  printf("Pulsa 's' para iniciar\n");
  scanf("%c", &algo);

  coord base;
  rmb_awake(&base.x, &base.y);
}

/*
esta funcion devuelve la rumba  ala base,
si encuentra un obstaculo,
cambia de direccion,
asi hasta llegar a la base
*/
void volver_base() 
{
    sensor_t rob = rmb_state();
    while (rob.x != posx || rob.y != posy) {

    //distancia desde la posicion actual al (1,1)
    float distanciax = posx - rob.x;
    float distanciay = posy - rob.y;  
    angle = atan2(distanciay, distanciax); //angulo entre la posicion actual y la base

    float variacio = angle - rob.head;

    if (variacio < 0)
    {
        variacio += 2*M_PI;
    }
    else if (variacio >= 2 * M_PI)
    {
        variacio -= 2 * M_PI;
    }
   
    rmb_turn(variacio);   //gira el angulo calculado
    
    // Moverse hacia la base con detección de obstáculos
    rmb_forward();
    rob = rmb_state();
    if (rmb_bumper()) {
        rmb_turn(-M_PI_2);
    }
    //detección de basura
    while(rmb_ifr() > 0) 
        rmb_clean();

    }
}


void ciclo()
{
    rmb_forward();
    sensor_t rob = rmb_state(); // actualiza estado en tiempo real
    static int extremos = 0; // els 3 primers choques seran de 90º pa que recorrega els extrems
    if(rmb_bumper())
    {
        extremos++;
        if (extremos < 4) angle = M_PI_2;
        else angle = rand()  / (float)RAND_MAX * M_PI - M_PI_2; 
        
        if (rmb_at_base()) angle = rand()  / (float)RAND_MAX * M_PI - M_PI_2; 
        rmb_turn(angle);
        rmb_forward();
    }
    
    //detección de basura
    while(rmb_ifr() > 0) 
        rmb_clean();

    if (rmb_battery() < 151.0)    // volvemos a la base y cargamos
    {
        volver_base();
        while (rmb_at_base() && rmb_battery() < 1000)
        {
            rmb_load();
        } 
    }

    printf("(%d, %d) ->", rob.y, rob.x);
}


void finalizar(){
    char algo;
    do 
    {
    printf("\nSIMULACION HECHA\n");
    printf("Pulsa 'e' para finalizar\n");
    scanf("%c", &algo);
    switch (algo)
    {
      case 'e':
        printf("\n");
        visualize();
        break;
    }
    }while (algo != 'e');
}

int main(int argc, char *argv[]){
    if(argc > 1)
        load_map(argv[1]);
    configure(iniciar, ciclo, finalizar, 2500);
    run();
} 