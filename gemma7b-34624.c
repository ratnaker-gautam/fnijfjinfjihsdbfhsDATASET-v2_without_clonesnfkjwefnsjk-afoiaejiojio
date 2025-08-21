//Gemma-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define PERIOD_TABLE_SIZE 118

int main()
{
    system("clear");

    // Print the periodic table header
    printf("   Periodic Table\n");
    printf("------------------------\n");

    // Create the table
    int table[PERIOD_TABLE_SIZE] = {
        // Group 1 - alkali metals
        1, 2, 3, 4, 5, 6, 7, 8, 9, 10,

        // Group 2 - alkaline earth metals
        11, 12, 13, 14, 15, 16, 17, 18,

        // Group 17 - halogens
        19, 20, 21, 22, 23, 24, 25,

        // Group 18 - noble gases
        26, 27, 28, 29, 30, 31, 32,

        // Group 3 - transition metals
        33, 34, 35, 36, 37, 38, 39, 40,

        // Group 4 - transition metals
        41, 42, 43, 44, 45, 46, 47, 48,

        // Group 5 - transition metals
        49, 50, 51, 52, 53, 54, 55, 56,

        // Group 6 - transition metals
        57, 58, 59, 60, 61, 62, 63, 64,

        // Group 7 - transition metals
        65, 66, 67, 68, 69, 70, 71, 72,

        // Group 8 - transition metals
        73, 74, 75, 76, 77, 78, 79, 80,

        // Group 9 - transition metals
        81, 82, 83, 84, 85, 86, 87, 88,

        // Group 10 - transition metals
        89, 90, 91, 92, 93, 94, 95, 96,

        // Group 11 - transition metals
        97, 98, 99, 100, 101, 102, 103, 104,

        // Group 12 - transition metals
        105, 106, 107, 108, 109, 110, 111, 112,

        // Group 13 - transition metals
        113, 114, 115, 116, 117, 118
    };

    // Print the table
    for (int i = 0; i < PERIOD_TABLE_SIZE; i++)
    {
        printf("%4d ", table[i]);
        if ((i + 1) % 18 == 0)
            printf("\n");
    }

    return 0;
}