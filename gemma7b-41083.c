//Gemma-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: immersive
#include <stdio.h>

int main()
{
    system("CLS");
    printf("Welcome to the Immersive C Periodic Table!\n");
    printf("-----------------------------------------\n");

    // Create a table of elements
    printf("Element | Symbol | Atomic Number | Proton Number | Electron Configuration |");
    printf("\n-----------------------------------------\n");

    // Loop over the elements
    for (int i = 1; i <= 118; i++)
    {
        // Get the element name, symbol, atomic number, and proton number
        char name[20];
        char symbol[3];
        int atomicNumber = i;
        int protonNumber = i;

        // Create the electron configuration
        char electronConfiguration[200];

        // Build the electron configuration
        buildElectronConfiguration(electronConfiguration, atomicNumber);

        // Print the element information
        printf("%-10s | %-3s | %d | %d | %s\n", name, symbol, atomicNumber, protonNumber, electronConfiguration);
    }

    printf("Thank you for exploring the Immersive C Periodic Table!\n");

    return 0;
}

void buildElectronConfiguration(char *configuration, int number)
{
    int i = 0;
    configuration[i++] = 'n';
    configuration[i++] = 'e';
    configuration[i++] = 'w';

    for (int electron = 1; electron <= number; electron++)
    {
        if (electron % 2 == 0)
        {
            configuration[i++] = 'p';
        }
        else
        {
            configuration[i++] = 'n';
        }
    }

    configuration[i] = '\0';
}