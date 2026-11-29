#pragma once

#define MAX_HRACU 6 //5 hracu
#define MAX_JMENO 50

enum smery { leva, prava, nahoru, dolu }; //leva = 0, prava = 1, nahoru = 2, dolu = 3

struct souradnice
{
    int x;
    int y;
};
struct souradnice_ocas
{
    int x[200];
    int y[200];
    int delka;
};
struct player
{
	char jmeno[MAX_JMENO];
	int hracovo_skore;
} Hrac; //tady je ten problem

int menu();
void Start();
void Vykresleni_pole();
void Vstup();
void Pohyb_hada();
void obtiznost();
void zapsani_hrace();
void vypsani_zebricku();
void Schovani_kurzoru();