//Gemma-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void generateTable()
{
    system("clear");
    printf("Periodic Table\n");
    printf("-------------------------\n");
    printf("Group\t\tElement\t\tAtomic No.\t\tSymbol\t\tProperties\n");
    printf("-------------------------\n");

    for (int i = 1; i <= 18; i++)
    {
        switch (i)
        {
            case 1:
                printf("I\t\tSodium\t\t11\t\tNa\t\tSoft, silvery, reactive\n");
                break;
            case 2:
                printf("II\t\tMagnesium\t\t12\t\tMg\t\tHard, silvery, reactive\n");
                break;
            case 3:
                printf("III\t\tAluminium\t\t13\t\tAl\t\tHard, silvery, reactive\n");
                break;
            case 4:
                printf("IV\t\tSilicon\t\t14\t\tSi\t\tHard, grayish, unreactive\n");
                break;
            case 5:
                printf("V\t\tPhosphorus\t\t15\t\tP\t\tWhite, waxy, reactive\n");
                break;
            case 6:
                printf("VI\t\tSulfur\t\t16\t\tS\t\tYellow, powdery, reactive\n");
                break;
            case 7:
                printf("VII\t\tChlorine\t\t17\t\tCl\t\tGreen-yellow, poisonous\n");
                break;
            case 8:
                printf("VIII\t\tArgon\t\t18\t\tAr\t\tInert\n");
                break;
            case 9:
                printf("I\t\tPotassium\t\t19\t\tK\t\tSoft, silvery, reactive\n");
                break;
            case 10:
                printf("II\t\tCalcium\t\t20\t\tCa\t\tHard, silvery, reactive\n");
                break;
            case 11:
                printf("III\t\tScandium\t\t21\t\tSc\t\tHard, silvery, reactive\n");
                break;
            case 12:
                printf("IV\t\tTitanium\t\t22\t\tTi\t\tHard, grayish, unreactive\n");
                break;
            case 13:
                printf("V\t\tVanadium\t\t23\t\tV\t\tHard, silvery, reactive\n");
                break;
            case 14:
                printf("VI\t\tChromium\t\t24\t\tCr\t\tHard, silvery, unreactive\n");
                break;
            case 15:
                printf("VII\t\tManganese\t\t25\t\tMn\t\tHard, grayish, reactive\n");
                break;
            case 16:
                printf("VIII\t\tIron\t\t26\t\tFe\t\tHard, silvery, reactive\n");
                break;
        }
    }
}

int main()
{
    generateTable();

    return 0;
}