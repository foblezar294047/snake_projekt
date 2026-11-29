#pragma once

enum smery {leva, prava, nahoru, dolu}; //leva = 0, prava = 1, nahoru = 2, dolu = 3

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

int menu();
void Herni_cyklus();
void Vykresleni_pole();
void Vstup();
void Pohyb_hada();
void obtiznost();
void Schovani_kurzoru();