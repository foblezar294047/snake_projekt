#include "zebricek.h"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "conio.h"

void zapsani_hrace(int skore)
{

    struct player hraci[MAX_HRACU];
    struct player Hrac;
    int pocet = 0;

    printf("\n%*sZadejte sve jmeno: ", 49, "");
    scanf_s("%s", Hrac.jmeno, MAX_JMENO);
    system("cls");

    FILE* soubor;
    fopen_s(&soubor, "zebricek.txt", "r");

    if (soubor != NULL)
    {
        while (pocet < 5 && fscanf_s(soubor, "%d-%49[^\n]\n", &hraci[pocet].skore, hraci[pocet].jmeno, (unsigned)_countof(hraci[pocet].jmeno)) == 2)
        {
            pocet++;
        }
        fclose(soubor);
    }

    Hrac.skore = skore;
    hraci[pocet] = Hrac;
    pocet++;

    for (int i = 0; i < pocet - 1; i++)
    {
        for (int j = i + 1; j < pocet; j++)
        {
            if (hraci[j].skore > hraci[i].skore)
            {
                struct player pomocna = hraci[i];
                hraci[i] = hraci[j];
                hraci[j] = pomocna;
            }
        }
    }

    fopen_s(&soubor, "zebricek.txt", "w");

    if (soubor != NULL)
    {
        for (int i = 0; i < pocet && i < 5; i++)
        {
            fprintf(soubor, "%d-%s\n", hraci[i].skore, hraci[i].jmeno);
        }
        fclose(soubor);
    }
}

void vypsani_zebricku()
{
    FILE* soubor;
    struct player hraci[MAX_HRACU];

    fopen_s(&soubor, "zebricek.txt", "r");

    if (soubor == NULL)
    {
        for (int i = 0; i < 8; i++)
        {
            printf("\n");                                   
        }
        printf("\n%*sZebricek se nepodarilo otevrit\n", 49, "");
        printf("\n%*sEnter pro navrat do menu\n", 49, "");
        _getch();
        return;
    }

    printf("\n%*s=== Zebricek hracu ===\n", 49, "");

    int poradi = 1;
    while (poradi <= MAX_HRACU && fscanf_s(soubor, "%d-%49[^\n]\n", &hraci[poradi - 1].skore, hraci[poradi - 1].jmeno, (unsigned)_countof(hraci[poradi - 1].jmeno)) == 2)
    {
        printf("%*s%d. %s - %d bodu\n", 49, "", poradi, hraci[poradi - 1].jmeno, hraci[poradi - 1].skore);
        poradi++;
    }

    if (poradi == 1)
    {
        printf("\n%*sZatim zde nejsou zadni hraci\n", 49, "");
    }

    printf("\n%*s======================\n", 49, "");

    _getch();

    fclose(soubor);
}