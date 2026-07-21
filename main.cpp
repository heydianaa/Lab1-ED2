// Universidad del Valle de Guatemala
// Electronica Digital 2
// Diana Mendez 241341
// Laboratorio 1

#include <Arduino.h>
#include "driver/gpio.h"
#include <stdio.h>
#include <stdint.h>

// botones pull down y pull up con rest ext
const int botoninc = 32;
const int botondec = 33;

//boton pull up rest int
const int botonmodo = 25;

//PINS LEDs
const int ledrojo = 23;
const int ledgelb = 22;
const int ledverde = 21;
const int ledazul = 19;

const int leds[4] = {ledrojo, ledgelb, ledverde, ledazul};
const int valoresLED[4] = {1, 2, 4, 8};

//----Variables----
int contador = 0;

// modo = 0 contador de décadas, 0-9
// modo = 1 contador binario, 0-15
int modo = 0;

void setup() {
    
    pinMode(botoninc, INPUT);
    pinMode(botondec, INPUT);
    pinMode(botonmodo, INPUT_PULLDOWN);

    pinMode(ledrojo, OUTPUT);
    pinMode(ledgelb, OUTPUT);
    pinMode(ledverde, OUTPUT);
    pinMode(ledazul, OUTPUT);

    pinMode(ledrojo, LOW);
    pinMode(ledgelb, LOW);
    pinMode(ledverde, LOW);
    pinMode(ledazul, LOW);

    mostrarContador();
}

void loop() {

    //---Cambiar modo---

    if (digitalRead(botonmodo) == LOW) {

        delay(50);

        if (digitalRead(botonmodo) == LOW) {

            if (modo == 0) {
                modo = 1;
            }
            else {
                modo = 0;
            }

            contador = 0;

            mostrarContador();
        }
    }

    if (digitalRead(botoninc) == HIGH) {

        contador = contador + 1;

        if (modo == 0) {

            if (contador > 9) {
                contador = 0;
            }
        }

        else {

            if (contador > 15) {
                contador = 0;
            }
        }
    }
}