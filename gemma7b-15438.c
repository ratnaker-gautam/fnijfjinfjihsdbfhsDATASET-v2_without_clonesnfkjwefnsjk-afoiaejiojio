//Gemma-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: excited
#include <stdio.h>
#include <stdlib.h>

#define MAX 118

int main()
{
    system("clear");
    printf("Behold the Majestic Periodic Table!\n");
    printf("------------------------\n");

    // Create a table of elements
    char element_symbols[MAX][3] = {
        {"H"}, {"He"}, {"Li"}, {"Be"}, {"Na"},
        {"Mg"}, {"Al"}, {"Si"}, {"K"}, {"Ca"},
        {"Sc"}, {"Ti"}, {"V"}, {"Cr"}, {"Mn"},
        {"Fe"}, {"Co"}, {"Ni"}, {"Cu"}, {"Zn"},
        {"Ga"}, {"As"}, {"Se"}, {"Br"}, {"Kr"},
        {"Rb"}, {"Sr"}, {"Yb"}, {"Zr"}
    };

    // Print the symbols
    for (int i = 0; i < MAX; i++)
    {
        printf("%s ", element_symbols[i]);
    }

    printf("\n");

    // Print the group numbers
    int group_numbers[MAX] = {
        1, 1, 1, 2, 1,
        2, 2, 2, 1, 2,
        3, 3, 3, 3, 3,
        4, 4, 4, 4, 4,
        18, 18, 18, 17, 18,
        1, 1, 1, 1, 1
    };

    for (int i = 0; i < MAX; i++)
    {
        printf("%d ", group_numbers[i]);
    }

    printf("\n");

    // Print the electron configurations
    char electron_configurations[MAX][20] = {
        {"2"}, {"2, 2"}, {"2, 1"}, {"2, 2"}, {"2, 2, 1"},
        {"2, 8"}, {"2, 8, 1"}, {"2, 8, 2"}, {"2, 8, 1"}, {"2, 8, 2"},
        {"2, 8, 2, 1"}, {"2, 8, 2, 2"}, {"2, 8, 2, 2, 1"}, {"2, 8, 2, 2, 2"}, {"2, 8, 2, 2, 2, 1"},
        {"2, 8, 2, 2, 2, 2"}, {"2, 8, 2, 2, 2, 2"}, {"2, 8, 2, 2, 2, 2"}, {"2, 8, 2, 2, 2, 2"}, {"2, 8, 2, 2, 2, 2"},
        {"2, 8, 2, 2, 2, 2, 1"}, {"2, 8, 2, 2, 2, 2, 2"}
    };

    for (int i = 0; i < MAX; i++)
    {
        printf("%s ", electron_configurations[i]);
    }

    printf("\n");

    return 0;
}