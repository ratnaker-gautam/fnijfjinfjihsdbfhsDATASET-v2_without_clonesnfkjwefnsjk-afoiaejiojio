//Gemma-7B DATASET v1.0 Category: Math exercise ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int i = 0;
    int n = 0;
    int a[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    printf("OMG!!! I am writing the craziest C Math exercise ever!!!\n");

    n = rand() % 10;
    i = a[n];
    printf("The number I picked is: %d\n", i);

    switch (i)
    {
        case 1:
            printf("You chose the number one, my friend!\n");
            break;
        case 2:
            printf("You chose the number two, my dear.\n");
            break;
        case 3:
            printf("You chose the number three, the lucky one!\n");
            break;
        case 4:
            printf("You chose the number four, the devil's number.\n");
            break;
        case 5:
            printf("You chose the number five, the master of the universe.\n");
            break;
        case 6:
            printf("You chose the number six, the symbol of harmony.\n");
            break;
        case 7:
            printf("You chose the number seven, the lucky number.\n");
            break;
        case 8:
            printf("You chose the number eight, the infinity.\n");
            break;
        case 9:
            printf("You chose the number nine, the mystery.\n");
            break;
        case 10:
            printf("You chose the number ten, the ultimate number.\n");
            break;
    }

    return 0;
}