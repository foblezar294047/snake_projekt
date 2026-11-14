#include "logika.h"
#include "stdio.h"
#include "stdlib.h"
#include "time.h"
#include "conio.h"
#include "windows.h"

/*
    TODO:  SOUBORY | po skonceni hry navrat do menu
*/
const int sirka = 20;  //Hraci pole (22, aby hraci pole bylo 40x20)
const int vyska = 10;
int x, y, jidloX, jidloY, skore;
int rychlost;
int ocasX[200], ocasY[200], delkaOcasu;
enum smery smer;
int konec;

int hra;

void Start()
{
    konec = 0;
    smer = prava;
    x = sirka / 2;
    y = vyska / 2;   //Spawn hada uprostřed smerem do prava

    srand(time(NULL)); //musí být time(NULL), protože by se jidlo spawnovalo na stejnem miste
    jidloX = rand() % sirka;      //Aby se nespawnulo mimo nebo v hranici
    jidloY = rand() % vyska;
    delkaOcasu = 0;

    while (konec != 1)
    {
        Vykresleni_pole();
        Vstup();
        Pohyb_hada();
        obtiznost();
        Sleep(rychlost);
    }
    printf("\nFinalni skore: %d\n", skore);
    
}

void Vykresleni_pole()
{
    printf("\033[H"); //ascii code pro escape (octal), ktery clearne obrazovku, [H -  vrati kurzor na zacatek 

    int leveOdsazeni = (120 - (sirka + 2)) / 2;             //Vypocitane pro zakladni velikost console
    int horniOdsazeni = (30 - (vyska + 4)) / 2;

    for (int i = 0; i < horniOdsazeni; i++)
    {
        printf("\n");                                       //Odsazeni dolu
    }

    printf("%*s", leveOdsazeni, "");                        //Odsazeni zleva | %*s je dynamicka sirka - zadame cislo + znak co tiskneme (%s je string)
    for (int i = 0; i < sirka + 2; i++)
    {
        printf("\xDB"); //Horni strana hranice
    }
    printf("\n");


    for (int i = 0; i < vyska; i++)
    {
        printf("%*s", leveOdsazeni, ""); // Odsazeni zleva 

        for (int j = 0; j < sirka; j++)
        {
            if (j == 0)
            {
                printf("\xDB");      //Leva strana hranice - \xDB je znak █ v hexdec
            }

            if (i == y && j == x)
            {
                printf("O"); //Hlava hada
            }
            else if (i == jidloY && j == jidloX)
            {
                printf("\xFE"); //Jidlo
            }
            else
            {
                int plne = 0;
                for (int k = 0; k < delkaOcasu; k++)
                {
                    if (ocasX[k] == j && ocasY[k] == i) //Hleda kde je ocas
                    {
                        printf("o"); //Ocas hada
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
    if (kbhit())   //Pokud zmackneme klavesu, tak vrati hodnotu co neni 0 > zacne switch case podminka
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
    case leva:
        x--;                //leva = 0, prava = 1, nahoru = 2, dolu = 3
        break;
    case prava:
        x++;
        break;
    case nahoru:
        y--;
        break;
    case dolu:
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
int menu()
{
    system("cls");
    for (int i = 0; i < ((30 - 8) / 2); i++)     //8 radku
    {
        printf("\n");
    }
    printf("%*s\xDB\xDB\xDB\xDB\xDB\xDB\xDB\n", (120 - strlen("\xDB\xDB\xDB\xDB\xDB\xDB\xDB")) / 2, "");
    printf("%*s\xDB HAD \xDB\n", (120 - strlen("\xDB HAD \xDB")) / 2, "");
    printf("%*s\xDB\xDB\xDB\xDB\xDB\xDB\xDB\n", (120 - strlen("\xDB\xDB\xDB\xDB\xDB\xDB\xDB")) / 2, "");
    printf("%*s1. Hrat\n", (120 - strlen("1. Hrat")) / 2, "");
    printf("%*s2. Zebricek\n", (120 - strlen("2. Zebricek")) / 2, "");
    printf("%*s3. Treti moznost\n\n", (120 - strlen("3. Treti moznost")) / 2, "");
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
