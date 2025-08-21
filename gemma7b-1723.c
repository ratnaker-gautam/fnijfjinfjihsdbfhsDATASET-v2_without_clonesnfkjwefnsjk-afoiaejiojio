//Gemma-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

int main()
{
    system("clear");
    printf("Welcome to the Quirky Chemical Kingdom!\n");
    printf("Please select an element from the periodic table below:\n");

    // Create a periodic table with unique elements
    printf("------------------------------------------------------------\n");
    printf("Group 1 ( alkali metals):\n");
    printf("Li | Na | K | Rb | Cs | Fr\n");
    printf("------------------------------------------------------------\n");
    printf("Group 2 ( alkaline earth metals):\n");
    printf("Be | Mg | Ca | Sr | Ba | Ra\n");
    printf("------------------------------------------------------------\n");
    printf("Group 17 ( halogens):\n");
    printf("F | Cl | Br | I | At\n");
    printf("------------------------------------------------------------\n");
    printf("Group 18 ( noble gases):\n");
    printf("He | Ne | Ar | Kr | Ra | Oganesson\n");
    printf("------------------------------------------------------------\n");

    // Get the element selected by the user
    char element;
    scanf("Enter the element symbol: ", &element);

    // Display the properties of the selected element
    switch (element)
    {
        case 'Li':
            printf("Element: Lithium\n");
            printf("Atomic number: 3\n");
            printf("Atomic mass: 6.940\n");
            printf("State: Solid\n");
            printf("Color: Silver\n");
            printf("Uses: Batteries, lighting\n");
            break;
        case 'Na':
            printf("Element: Sodium\n");
            printf("Atomic number: 11\n");
            printf("Atomic mass: 22.989\n");
            printf("State: Solid\n");
            printf("Color: Silver\n");
            printf("Uses: Cooking salt, soap\n");
            break;
        case 'K':
            printf("Element: Potassium\n");
            printf("Atomic number: 19\n");
            printf("Atomic mass: 38.222\n");
            printf("State: Solid\n");
            printf("Color: Silver\n");
            printf("Uses: Batteries, medicine\n");
            break;
        case 'Rb':
            printf("Element: Rubidium\n");
            printf("Atomic number: 37\n");
            printf("Atomic mass: 84.947\n");
            printf("State: Solid\n");
            printf("Color: Silver\n");
            printf("Uses: Medical purposes\n");
            break;
        case 'Cs':
            printf("Element: Cesium\n");
            printf("Atomic number: 55\n");
            printf("Atomic mass: 132.985\n");
            printf("State: Solid\n");
            printf("Color: Silver\n");
            printf("Uses: Medical purposes\n");
            break;
        case 'Fr':
            printf("Element: Francium\n");
            printf("Atomic number: 87\n");
            printf("Atomic mass: 221.000\n");
            printf("State: Solid\n");
            printf("Color: Unknown\n");
            printf("Uses: Not yet known\n");
            break;
        default:
            printf("Invalid element selection.\n");
    }

    return 0;
}