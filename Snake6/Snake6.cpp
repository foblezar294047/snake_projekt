#include "snake6.h"
#include "logika.h"
#include "stdio.h"
#include "stdlib.h"
#include "time.h"
#include "conio.h"
#include "windows.h"


int main()
{
    
    while (1)
    {
        int hra = menu();
        
        system("cls");
        Schovani_kurzoru();
        if (hra == 1)
        {
            Start();
            zapsani_hrace();
            printf("dej enter k navratu do menu");
            _getch();
            system("color 07"); //vyresetuje barvu 
        }
        if (hra == 2)
        {
            system("cls");
            vypsani_zebricku();
            printf("dej enter k navratu do menu");
            _getch();
        }
		if (hra == 3)
		{
			break;
		}
    }
    return 0;
}