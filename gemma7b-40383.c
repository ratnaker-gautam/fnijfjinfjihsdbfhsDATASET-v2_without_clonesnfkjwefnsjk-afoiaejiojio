//Gemma-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PERIOD_TABLE_SIZE 118
#define MAX_NUMBER_OF_ELECTRON_SHELL 4

typedef struct ElectronShell
{
    int electronNumber;
    char electronShellSymbol[MAX_NUMBER_OF_ELECTRON_SHELL];
} ElectronShell;

ElectronShell electronShell[PERIOD_TABLE_SIZE];

void initializeElectronShell(void)
{
    for (int i = 0; i < PERIOD_TABLE_SIZE; i++)
    {
        electronShell[i].electronNumber = -1;
        electronShell[i].electronShellSymbol[0] = '\0';
    }
}

void addElectronShell(int elementNumber, char* electronShellSymbol)
{
    electronShell[elementNumber].electronNumber = electronShell[elementNumber].electronNumber + 1;
    strcpy(electronShell[elementNumber].electronShellSymbol, electronShellSymbol);
}

int main()
{
    initializeElectronShell();
    addElectronShell(1, "He");
    addElectronShell(2, "Li");
    addElectronShell(3, "Na");
    addElectronShell(4, "Be");
    addElectronShell(6, "O");
    addElectronShell(9, "F");

    for (int i = 0; i < PERIOD_TABLE_SIZE; i++)
    {
        if (electronShell[i].electronNumber != -1)
        {
            printf("Element: %d, Electron Shell: %s\n", i, electronShell[i].electronShellSymbol);
        }
    }

    return 0;
}