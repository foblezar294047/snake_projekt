#include "snake_final.h"
#include "logika.h"
#include "stdio.h"
#include "stdlib.h"
#include "zebricek.h"
#include "time.h"
#include "conio.h"
#include "windows.h"


int main()
{
    int hra;
    do
    {
        hra = menu();

        system("cls");
        Schovani_kurzoru();
        switch (hra)
        {
            case 1:
                Herni_cyklus();
                break;
            case 2:
                vypsani_zebricku();
                break;
            case 3:
                break;
            default:
                break;
        }
    } while (hra != 3);

    return 0;
}