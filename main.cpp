// Universidad del Valle de Guatemala
// Electronica Digital 2
// Diana Mendez 241341
// Laboratorio 1

#include <Arduino.h>
#include "driver/gpio.h"
#include <stdint.h>

#define ledroja  GPIO_NUM_23
#define ledgelb  GPIO_NUM_22
#define ledverde GPIO_NUM_21
#define ledazul  GPIO_NUM_19

#define botoninc  GPIO_NUM_33
#define botondec  GPIO_NUM_25
#define botonmodo GPIO_NUM_26

// ----Variables----

uint8_t contador = 0;

// false = contador de décadas, 0 a 9
// true  = contador binario, 0 a 15
bool modo = false;


// Declaraciones de funciones
void mostrarNumero(uint8_t numero);
void revisarIncremento();
void revisarDecremento();
void revisarModo();

void setup() {

  gpio_set_direction(botoninc, GPIO_MODE_INPUT);
  gpio_set_direction(botondec, GPIO_MODE_INPUT);
  gpio_set_direction(botonmodo, GPIO_MODE_INPUT);

  gpio_set_direction(ledroja, GPIO_MODE_OUTPUT);
  gpio_set_direction(ledgelb, GPIO_MODE_OUTPUT);
  gpio_set_direction(ledverde, GPIO_MODE_OUTPUT);
  gpio_set_direction(ledazul, GPIO_MODE_OUTPUT);

  gpio_set_level(ledroja, 0);
  gpio_set_level(ledgelb, 0);
  gpio_set_level(ledverde, 0);
  gpio_set_level(ledazul, 0);

  // boton modo pull down interno
  gpio_set_pull_mode(botonmodo, GPIO_PULLDOWN_ONLY);

  mostrarNumero(contador);
}

void loop() {

  rmodo();
  inc();
  dec();
}




void mostrarNumero(uint8_t numero) {

  gpio_set_level(ledroja, numero & 1);
  gpio_set_level(ledgelb, (numero >> 1) & 1);
  gpio_set_level(ledverde, (numero >> 2) & 1);
  gpio_set_level(ledazul, (numero >> 3) & 1);
}


void rmodo() {

  if (gpio_get_level(botonmodo) == 1) {

    delay(40);

    if (gpio_get_level(botonmodo) == 1) {

      modo = !modo;

      contador = 0;
      mostrarNumero(contador);

      while (gpio_get_level(botonmodo) == 1) {
        delay(10);
      }
    }
  }
}



void inc() {

  // Pull-down físico: presionado = 1
  if (gpio_get_level(botoninc) == 1) {

    delay(40);

    if (gpio_get_level(botoninc) == 1) {

      if (modo == false) {

        // Contador de décadas
        if (contador == 9) {
          contador = 0;
        }
        else {
          contador++;
        }
      }
      else {

        // Contador binario
        if (contador == 15) {
          contador = 0;
        }
        else {
          contador++;
        }
      }

      mostrarNumero(contador);

      while (gpio_get_level(botoninc) == 1) {
        delay(10);
      }
    }
  }
}

void dec() {

  if (gpio_get_level(botondec) == 0) {

    delay(40);

    if (gpio_get_level(botondec) == 0) {

      if (modo == false) {

        // Contador de décadas
        if (contador == 0) {
          contador = 9;
        }
        else {
          contador--;
        }
      }
      else {

        // Contador binario
        if (contador == 0) {
          contador = 15;
        }
        else {
          contador--;
        }
      }

      mostrarNumero(contador);

      while (gpio_get_level(botondec) == 0) {
        delay(10);
      }
    }
  }
}
