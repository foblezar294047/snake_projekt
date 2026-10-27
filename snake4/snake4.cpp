#include "snake4.h"
#include "stdio.h"
#include "stdlib.h"
#include "time.h"
#include "conio.h"
#include "windows.h"

/*
    TODO: Jidlo se spawnuje v hadovi | Velikost pole ocasX a ocasY | Zadani vlastni velikosti pole
    TODO: Menu, zadani vlastni velikosti pole, barvy, vzhled hada atd., barvy, ruzne levely | mozna i vycentrovani
*/

const int sirka = 42;  //Hraci pole (42, aby hraci pole bylo 40x20)
const int vyska = 20;
int x, y, jidloX, jidloY, skore;
int ocasX[100], ocasY[100], delkaOcasu;
int konec;
int smer; //leva = 0, prava = 1, nahoru = 2, dolu = 3

void Start() 
{
    konec = 0;
    smer = 1; 
    x = sirka / 2;
    y = vyska / 2;   //Spawn hada uprostřed smerem do prava

    srand(time(NULL)); //musí být time(NULL), protože by se jidlo spawnovalo na stejnem miste
    jidloX = rand() % sirka;      //Aby se nespawnulo mimo nebo v hranici
    jidloY = rand() % vyska;
    skore = 0;
    delkaOcasu = 0;
}

void Vykresleni_pole() 
{
    printf("\033[H"); //ascii code pro escape (octal), ktery clearne obrazovku, [H -  vrati kurzor na zacatek 

    for (int i = 0; i < sirka + 2; i++)
    {
        printf("#"); //Horni strana hranice
    }  
    printf("\n");
    for (int i = 0; i < vyska; i++) 
    {
        for (int j = 0; j < sirka; j++) 
        {               
            if (j == 0) 
            {
                printf("#");      //Leva strana hranice
            }

            if (i == y && j == x)
            {
                printf("X"); //Hlava hada
            }
            else if (i == jidloY && j == jidloX)
            {
                printf("O"); //Jidlo
            }
            else 
            {
                int plne = 0;
                for (int k = 0; k < delkaOcasu; k++)         
                {
                    if (ocasX[k] == j && ocasY[k] == i) //Hleda kde je ocas
                    {
                        printf("x"); //Ocas hada
                        plne = 1;        //Znamena ze misto v poli je uz plne, aby se tam netisklo " "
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
                printf("#"); //Prava strana hranice
            }
        }
        printf("\n");
    }

    for (int i = 0; i < sirka + 2; i++)
    {
        printf("#");       //Dolni strana hranice
    }
    printf("\n");

    printf("Skore: %d\n", skore);
    printf("Ovladani: W, A, S, D, X (Konec)\n");
}

void Vstup() 
{
    if (kbhit())   //Pokud zmackneme klavesu, tak vrati hodnotu co neni 0 > spusti se switch case podminka
    { 
        switch (getch()) 
        {
        case 'a':
            if (smer != 1) smer = 0;         //leva = 0, prava = 1, nahoru = 2, dolu = 3 
            break;
        case 'd':
            if (smer != 0) smer = 1;
            break;
        case 'w':
            if (smer != 3) smer = 2;
            break;
        case 's':
            if (smer != 2) smer = 3;
            break;
        case 'x':
            konec = 1;
            break;
        }
    }
}

void Pohyb_hada() 
{
    int predchoziX = ocasX[0];
    int predchoziY = ocasY[0];
    int predchozi2X, predchozi2Y; //Pomocna promenna
    ocasX[0] = x;                    //Aby se posunul ocas za hlavou
    ocasY[0] = y;

    for (int i = 1; i < delkaOcasu; i++)  //i = 1 protoze se cyklus uz jednou provedl v radcich nad 
    {
        predchozi2X = ocasX[i];
        predchozi2Y = ocasY[i];
        ocasX[i] = predchoziX;
        ocasY[i] = predchoziY;             //Posunuti ocasu
        predchoziX = predchozi2X;
        predchoziY = predchozi2Y;
    }

    switch (smer) //Zmena pozice (souradnic) hlavy hada
    {
    case 0:
        x--;                //leva = 0, prava = 1, nahoru = 2, dolu = 3
        break;
    case 1:
        x++;
        break;
    case 2:
        y--;
        break;
    case 3:
        y++;
        break;
    }

    if (x < 0 || x >= sirka || y < 0 || y >= vyska)  //Pokud hlava je v hranici
    {
        konec = 1;
    }

    for (int i = 0; i < delkaOcasu; i++) 
    {
        if (ocasX[i] == x && ocasY[i] == y)     //Pokud hlava je v ocasu
        {
            konec = 1;
        }
    }

    if (x == jidloX && y == jidloY)   //Pokud hlava je v jidle
    {
        skore += 1;
        int zasahuje;
        do          
        {
            zasahuje = 0;
            jidloX = rand() % sirka;       //Znovu spawne jidlo
            jidloY = rand() % vyska;

            if (jidloX == x && jidloY == y)  //Pokud se spawne v hlave hada, tak se opakuje cyklus
            {
                zasahuje = 1;
            }

            for (int i = 0; i < delkaOcasu; i++)  //Pokud se spawne v ocase hada
            {
                if (jidloX == ocasX[i] && jidloY == ocasY[i])
                {
                    zasahuje = 1;
                    break;       //Abychom necheckovali cely ocas
                }
            }
        } while (zasahuje == 1);
        
        if (delkaOcasu > 0)     //Protoze se vzdy po snězení jidla ukazovala cast hada v (0, 0) 
        {
            ocasX[delkaOcasu] = ocasX[delkaOcasu - 1];
            ocasY[delkaOcasu] = ocasY[delkaOcasu - 1];
        }
        else
        {
            ocasX[delkaOcasu] = x;
            ocasY[delkaOcasu] = y;
        }
        delkaOcasu++;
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

int main() 
{
    Schovani_kurzoru();
    Start();
    while (konec != 1) 
    {
        Vykresleni_pole();
        Vstup();
        Pohyb_hada();
        Sleep(100); // 100 ms - cim mensi hodnota, tim rychlejsi
    }

    printf("\nFinalni skore: %d\n", skore);
    return 0;
}
