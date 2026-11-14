#include "snake4.h"
#include "logika.h"
#include "stdio.h"
#include "stdlib.h"
#include "time.h"
#include "conio.h"
#include "windows.h"


int main() 
{
    int hra = menu();
    system("cls");
    Schovani_kurzoru();
    if (hra == 1)
    {
        Start();
    }
    
    return 0;
}
