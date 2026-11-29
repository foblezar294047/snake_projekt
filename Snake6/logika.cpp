#include "logika.h"
#include "stdio.h"
#include "stdlib.h"
#include "time.h"
#include "conio.h"
#include "windows.h"
#include "string.h"

/*
    TODO:  vycentrování žebříčku| DŮLEŽITÉ (řádek 36, 270, 271 a logika.h): po znovuspuštění programu háže error ohledně ukazatele na strukturu "Hrac", že prý už je definovaná (když se znění název proměné, tak program zas funguje, ale jen jednou.)
*/
const int sirka = 20;  //Hraci pole )
const int vyska = 10;
int skore;
int rychlost;
enum smery smer;
int konec;
struct souradnice hlava, jidlo;
struct souradnice_ocas ocas;



void Start()
{
    konec = 0;
    smer = prava;
    hlava.x = sirka / 2;
    hlava.y = vyska / 2;   //Spawn hada uprostřed smerem do prava

    srand(time(NULL)); //musí být time(NULL), protože by se jidlo spawnovalo na stejnem miste
    jidlo.x = rand() % sirka;      //Aby se nespawnulo mimo nebo v hranici
    jidlo.y = rand() % vyska;
    ocas.delka = 0;

    printf("\nzadejte sve jmeno: ");
    scanf_s("%s", Hrac.jmeno, sizeof(Hrac.jmeno));
    system("cls");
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
                    if (ocas.x[k] == j && ocas.y[k] == i) //Hleda kde je ocas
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

    switch (smer) //Zmena pozice (souradnic) hlavy hada
    {
    case leva:
        hlava.x--;                //leva = 0, prava = 1, nahoru = 2, dolu = 3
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
            jidlo.x = rand() % sirka;       //Znovu spawne jidlo
            jidlo.y = rand() % vyska;

            if (jidlo.x == hlava.x && jidlo.y == hlava.y)  //Pokud se spawne v hlave hada, tak se opakuje cyklus
            {
                zasahuje = 1;
            }

            for (int i = 0; i < ocas.delka; i++)  //Pokud se spawne v ocase hada
            {
                if (jidlo.x == ocas.x[i] && jidlo.y == ocas.y[i])
                {
                    zasahuje = 1;
                    break;       //Abychom necheckovali cely ocas
                }
            }
        } while (zasahuje == 1);

        if (ocas.delka > 0)     //Protoze se vzdy po snězení jidla ukazovala cast hada v (0, 0) 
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
    for (int i = 0; i < ((30 - 8) / 2); i++)     //8 radku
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
void zapsani_hrace()
{
    {
        struct player hraci[MAX_HRACU];
        int pocet = 0;

        FILE* soubor;

        fopen_s(&soubor, "zebricek1.txt", "r"); // Otevření souboru pro čtení

        if (soubor != NULL)
        {
            while (pocet < 5 && fscanf_s(soubor, "%d-%49[^\n]\n", &hraci[pocet].hracovo_skore, hraci[pocet].jmeno, (unsigned)_countof(hraci[pocet].jmeno)) == 2)
            {
                pocet++;
            }

            fclose(soubor);
        }

        Hrac.hracovo_skore = skore;  // Přidání nového hráče
        hraci[pocet] = Hrac;
        pocet++;

        for (int i = 0; i < pocet - 1; i++) // Seřazení hráčů od nejvyššího skóre
        {
            for (int j = i + 1; j < pocet; j++)
            {
                if (hraci[j].hracovo_skore > hraci[i].hracovo_skore)
                {
                    struct player pomocna = hraci[i];
                    hraci[i] = hraci[j];
                    hraci[j] = pomocna;
                }
            }
        }

        fopen_s(&soubor, "zebricek1.txt", "w"); // Zápis maximálně 5 nejlepších hráčů

        if (soubor != NULL)
        {
            for (int i = 0; i < pocet && i < 5; i++)
            {
                fprintf(soubor, "%d-%s\n",
                    hraci[i].hracovo_skore,
                    hraci[i].jmeno);
            }

            fclose(soubor);
        }
    }
}
void vypsani_zebricku()
{

    FILE* soubor;
    struct player hraci[MAX_HRACU];

    fopen_s(&soubor, "zebricek1.txt", "r");

    if (soubor == NULL)
    {
        printf("Zebricek se nepodarilo otevrit.\n");
        return;
    }

    printf("\n===== ZEBRICEK HRACU =====\n");

    int poradi = 1;

    while (fscanf_s(soubor, "%d-%49[^\n]\n", &hraci[poradi - 1].hracovo_skore, hraci[poradi - 1].jmeno, (unsigned)_countof(hraci[poradi - 1].jmeno)) == 2)
        {
            printf("%d. %s - %d bodu\n", poradi, hraci[poradi - 1].jmeno, hraci[poradi - 1].hracovo_skore);
            poradi++;
        }

        if (poradi == 1)
        {
            printf("Zatim zde nejsou zadni hraci.\n");
        }

        printf("==========================\n");

        fclose(soubor);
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