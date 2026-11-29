#pragma once
#define MAX_HRACU 6
#define MAX_JMENO 50

struct player
{
    char jmeno[MAX_JMENO];
    int skore;
};

void zapsani_hrace(int skore);
void vypsani_zebricku();