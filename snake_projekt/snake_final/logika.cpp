#include "logika.h"
#include "zebricek.h"
#include "stdio.h"
#include "stdlib.h"
#include "time.h"
#include "conio.h"
#include "windows.h"
#include "string.h"

const int sirka = 20; 
const int vyska = 10;
int leveOdsazeni = (120 - (sirka + 2)) / 2;
int horniOdsazeni = (30 - (vyska + 4)) / 2;
int skore;
int rychlost;
enum smery smer;
int konec;
struct souradnice hlava, jidlo;
struct souradnice_ocas ocas;



void Herni_cyklus()
{
    konec = 0;
    skore = 0;
    smer = prava;
    hlava.x = sirka / 2;
    hlava.y = vyska / 2;   

    srand(time(NULL)); 
    jidlo.x = rand() % sirka;      
    jidlo.y = rand() % vyska;
    ocas.delka = 0;

    while (konec != 1)
    {
        Vykresleni_pole();
        Vstup();
        Pohyb_hada();
        obtiznost();
        Sleep(rychlost);
    }

    printf("\n%*sFinalni skore: %d\n", leveOdsazeni, "", skore);

    zapsani_hrace(skore);

    for (int i = 0; i < horniOdsazeni; i++)
    {
        printf("\n");                                  
    }
    printf("%*sEnter pro navrat do menu\n", leveOdsazeni, "");
    _getch();
    system("color 07"); //vyresetuje barvu
}

void Vykresleni_pole()
{
    printf("\033[H");  

    for (int i = 0; i < horniOdsazeni; i++)
    {
        printf("\n");                        //Vycentrovani           
    }

    printf("%*s", leveOdsazeni, "");                        
    for (int i = 0; i < sirka + 2; i++)
    {
        printf("\xDB"); //Horni strana hranice
    }
    printf("\n");


    for (int i = 0; i < vyska; i++)
    {
        printf("%*s", leveOdsazeni, ""); 

        for (int j = 0; j < sirka; j++)
        {
            if (j == 0)
            {
                printf("\xDB");     
            }

            if (i == hlava.y && j == hlava.x)
            {
                printf("O"); //Hlava hada
            }
            else if (i == jidlo.y && j == jidlo.x)
            {
                printf("\xFE"); //Jidlo
            }
            else
            {
                int plne = 0;
                for (int k = 0; k < ocas.delka; k++)
                {
                    if (ocas.x[k] == j && ocas.y[k] == i) 
                    {
                        printf("o"); //Ocas hada
                        plne = 1;        
                        break;
                    }
                }
                if (plne == 0)
                {
                    printf(" ");
                }
            }

            if (j == sirka - 1)
            {
                printf("\xDB"); //Prava strana hranice
            }
        }
        printf("\n");
    }

    printf("%*s", leveOdsazeni, "");
    for (int i = 0; i < sirka + 2; i++)
    {
        printf("\xDB");       //Dolni strana hranice
    }
    printf("\n");

    printf("%*sSkore: %d\n", leveOdsazeni, "", skore);
    printf("%*sOvladani: W, A, S, D, X (Konec)\n", leveOdsazeni, "");
}

void Vstup()
{
    if (kbhit())   
    {
        switch (getch())
        {
        case 'a':
            if (smer != prava) smer = leva;
            break;
        case 'd':
            if (smer != leva) smer = prava;
            break;
        case 'w':
            if (smer != dolu) smer = nahoru;
            break;
        case 's':
            if (smer != nahoru) smer = dolu;
            break;
        case 'x':
            konec = 1;
            break;
        }
    }
}

void Pohyb_hada()
{
    if (ocas.delka > 0)
    {
        for (int i = ocas.delka - 1; i > 0; i--)
        {
            ocas.x[i] = ocas.x[i - 1];
            ocas.y[i] = ocas.y[i - 1];
        }
        ocas.x[0] = hlava.x;
        ocas.y[0] = hlava.y;
    }

    switch (smer) 
    {
    case leva:
        hlava.x--;                
        break;
    case prava:
        hlava.x++;
        break;
    case nahoru:
        hlava.y--;
        break;
    case dolu:
        hlava.y++;
        break;
    }

    if (hlava.x < 0 || hlava.x >= sirka || hlava.y < 0 || hlava.y >= vyska)  //Pokud hlava je v hranici
    {
        konec = 1;
    }

    for (int i = 0; i < ocas.delka; i++)
    {
        if (ocas.x[i] == hlava.x && ocas.y[i] == hlava.y)     //Pokud hlava je v ocasu
        {
            konec = 1;
        }
    }

    if (hlava.x == jidlo.x && hlava.y == jidlo.y)   //Pokud hlava je v jidle
    {
        skore += 1;
        int zasahuje;
        do
        {
            zasahuje = 0;
            jidlo.x = rand() % sirka;       
            jidlo.y = rand() % vyska;

            if (jidlo.x == hlava.x && jidlo.y == hlava.y)  
            {
                zasahuje = 1;
            }

            for (int i = 0; i < ocas.delka; i++)  //Pokud se spawne v ocase hada
            {
                if (jidlo.x == ocas.x[i] && jidlo.y == ocas.y[i])
                {
                    zasahuje = 1;
                    break;       
                }
            }
        } while (zasahuje == 1);

        if (ocas.delka > 0)      
        {
            ocas.x[ocas.delka] = ocas.x[ocas.delka - 1];
            ocas.y[ocas.delka] = ocas.y[ocas.delka - 1];
        }
        else
        {
            ocas.x[ocas.delka] = hlava.x;
            ocas.y[ocas.delka] = hlava.y;
        }
        ocas.delka++;
    }
}
int menu()
{
    int hra;
    system("cls");
    for (int i = 0; i < ((30 - 8) / 2); i++)     
    {
        printf("\n");
    }
    printf("%*s\xDB\xDB\xDB\xDB\xDB\xDB\xDB\n", (120 - strlen("\xDB\xDB\xDB\xDB\xDB\xDB\xDB")) / 2, "");
    printf("%*s\xDB HAD \xDB\n", (120 - strlen("\xDB HAD \xDB")) / 2, "");
    printf("%*s\xDB\xDB\xDB\xDB\xDB\xDB\xDB\n", (120 - strlen("\xDB\xDB\xDB\xDB\xDB\xDB\xDB")) / 2, "");
    printf("%*s1. Hrat\n", (120 - strlen("1. Hrat")) / 2, "");
    printf("%*s2. Zebricek\n", (120 - strlen("2. Zebricek")) / 2, "");
    printf("%*s3. Konec\n\n", (120 - strlen("3. Konec")) / 2, "");
    printf("%*sVolba: ", (120 - strlen("Volba: ")) / 2, "");
    scanf_s("%d", &hra);
    return hra;

}

void obtiznost()
{
    if (skore < 10)
    {
        rychlost = 200; // 200 ms
        system("color 0A"); //zelená barva
    }
    else if (skore < 20)
    {
        rychlost = 150; // 150 ms 
        system("color 06"); //žlutá barva
    }
    else if (skore < 30)
    {
        rychlost = 100; // 100 ms
        system("color 04"); //červená barva
    }
    else
    {
        rychlost = 80; // 80 ms
        system("color 05"); //fialová barva
    }
}

void Schovani_kurzoru()     //Schovani kurzoru od AI, ktery porad blikal
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}