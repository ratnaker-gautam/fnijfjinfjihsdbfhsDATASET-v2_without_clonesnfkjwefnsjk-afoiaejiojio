//Gemma-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 118

int main()
{
    system("clear");

    printf("Welcome to the Spectacular C Periodic Table!\n");
    printf("-------------------------\n");

    // Create the table header
    printf("Group\t\tElement\t\tSymbol\t\tAtomic Number\t\tDensity\n");
    printf("-------------------------\n");

    // Populate the table with data
    for (int i = 0; i < MAX; i++)
    {
        char element[20];
        char symbol[3];
        int atomicNumber;
        float density;

        // Get the element name, symbol, atomic number, and density
        element[0] = '\0';
        symbol[0] = '\0';
        atomicNumber = 0;
        density = 0.0f;

        // Fill in the data for each element
        switch (i)
        {
            case 0:
                strcpy(element, "Hydrogen");
                strcpy(symbol, "H");
                atomicNumber = 1;
                density = 0.0899f;
                break;
            case 1:
                strcpy(element, "Helium");
                strcpy(symbol, "He");
                atomicNumber = 2;
                density = 0.1220f;
                break;
            // Add more cases for the remaining elements...
        }

        // Print the element data
        printf("%d\t\t%s\t\t%s\t\t%d\t\t%.2f\n", atomicNumber, element, symbol, atomicNumber, density);
    }

    // Print the table footer
    printf("-------------------------\n");
    printf("Thank you for exploring the C Periodic Table!\n");

    return 0;
}