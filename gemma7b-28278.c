//Gemma-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define PERIOD 0x2E
#define EMPTY 0x20

int main()
{
    system("clear");
    printf("   /\\_/)  /|__)  /|__)\n");
    printf("  / \_) \__) \__) |__|\n");
    printf("  \__) \__) \__) \__) |__|\n");
    printf("   \__) \__) \__) \__) |__|\n");
    printf("   /\_/) \__) \__) \__) |__|\n");

    printf("Element Table\n");
    printf("-------------------------\n");
    printf("Group | Name | Symbol | Atomic Number | Properties |\n");
    printf("-------------------------\n");

    for (int row = 0; row < 18; row++)
    {
        for (int col = 0; col < 18; col++)
        {
            if (col == 0)
            {
                printf("%c ", (row + 1) / 18 + 1);
            }
            else if (col == 1)
            {
                printf("%c ", 'A' + row);
            }
            else if (col == 2)
            {
                printf("%c ", 'A' + row);
            }
            else if (col == 3)
            {
                printf("%c ", row + 1);
            }
            else
            {
                printf("%c ", EMPTY);
            }
        }

        printf("\n");
    }

    printf("Table Key\n");
    printf("-------------------------\n");
    printf("Group Number - Vertical columns\n");
    printf("Name - Horizontal rows\n");
    printf("Symbol - Letter symbols\n");
    printf("Atomic Number - Unique identifier for each element\n");
    printf("Properties - Physical and chemical properties\n");

    return 0;
}