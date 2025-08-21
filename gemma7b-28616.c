//Gemma-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void periodicTable(void)
{
    system("clear");
    printf("\n\t\tPeriodic Table\n\n");
    printf("----------------------------------------\n");
    printf("Group | Element | Symbol | Atomic Number | Properties\n");
    printf("----------------------------------------\n");

    // Loop through the elements
    for (int i = 1; i <= 118; i++)
    {
        printf("%2d | ", i);
        switch (i)
        {
            case 1:
                printf("Hydrogen | H | 1 | Gas\n");
                break;
            case 2:
                printf("Helium | He | 2 | Gas\n");
                break;
            case 3:
                printf("Lithium | Li | 3 | Alkali Metal\n");
                break;
            case 4:
                printf("Sodium | Na | 4 | Alkali Metal\n");
                break;
            case 5:
                printf("Potassium | K | 5 | Alkali Metal\n");
                break;
            case 6:
                printf("Calcium | Ca | 6 | Alkaline Earth Metal\n");
                break;
            case 7:
                printf("Scandium | Sc | 7 | Transition Metal\n");
                break;
            case 8:
                printf("Iron | Fe | 8 | Transition Metal\n");
                break;
            case 9:
                printf("Cobalt | Co | 9 | Transition Metal\n");
                break;
            case 10:
                printf("Nickel | Ni | 10 | Transition Metal\n");
                break;
            case 11:
                printf("Magnesium | Mg | 12 | Alkaline Earth Metal\n");
                break;
            case 12:
                printf("Aluminum | Al | 13 | Transition Metal\n");
                break;
            case 13:
                printf("Silicon | Si | 14 | Transition Metal\n");
                break;
            case 14:
                printf("Phosphorus | P | 15 | Phosphorus\n");
                break;
            case 15:
                printf("Sulfur | S | 16 | Nonmetal\n");
                break;
            case 16:
                printf("Oxygen | O | 16 | Gas\n");
                break;
            case 17:
                printf("Fluorine | F | 19 | Halogen\n");
                break;
            case 18:
                printf("Neon | Ne | 10 | Gas\n");
                break;
            case 19:
                printf("Potassium | K | 19 | Alkali Metal\n");
                break;
            case 20:
                printf("Calcium | Ca | 20 | Alkaline Earth Metal\n");
                break;
            case 21:
                printf("Scandium | Sc | 21 | Transition Metal\n");
                break;
            case 22:
                printf("Titanium | Ti | 22 | Transition Metal\n");
                break;
            case 23:
                printf("Chromium | Cr | 24 | Transition Metal\n");
                break;
            case 24:
                printf("Manganese | Mn | 25 | Transition Metal\n");
                break;
            case 25:
                printf("Iron | Fe | 26 | Transition Metal\n");
                break;
            case 26:
                printf("Cobalt | Co | 27 | Transition Metal\n");
                break;
            case 27:
                printf("Nickel | Ni | 28 | Transition Metal\n");
                break;
            case 28:
                printf("Copper | Cu | 29 | Transition Metal\n");
                break;
            case 29:
                printf("Zinc | Zn | 30 | Transition Metal\n");
                break;
            case 30:
                printf("Gallium | Ga | 31 | Transition Metal\n");
                break;
            case 32:
                printf("Germanium | Ge | 32 | Transition Metal\n");
                break;
            case 33:
                printf("Arsenic | As | 33 | Metalloid\n");
                break;
            case 34:
                printf("Selenium | Se | 34 | Nonmetal\n");
                break;
            case 35:
                printf("Bromine | Br | 35 | Halogen\n");
                break;
            case 36:
                printf("Krypton | Kr | 36 | Gas\n");
                break;
            case 37:
                printf("Rubidium | Rb | 37 | Alkali Metal\n");
                break;
            case 38:
                printf("Strontium | Sr | 38 | Alkaline Earth Metal\n");
                break;
            case 39:
                printf("Ytterbium | Yb | 39 | Transition Metal\n");
                break;
            case 40:
                printf("Zirconium | Zr | 40 | Transition Metal\n");
                break;
            case 41:
                printf("Niobium | Nb | 41 | Transition Metal\n");
                break;
            case 42:
                printf("Molybdenum | Mo | 42 | Transition Metal\n");
                break;
            case 43:
                printf("Ruthenium | Ru | 44 | Transition Metal\n");
                break;
            case 44:
                printf("Tantalum | Ta | 43 | Transition Metal\n");
                break;
            case 45:
                printf("Chromium | Cr | 45 | Transition Metal\n");
                break;
            case 46:
                printf("Tungsten | W | 46 | Transition Metal\n");
                break;
            case 47:
                printf("Rhenium | Re | 47 | Transition Metal\n");
                break;
            case 48:
                printf("Oganesson | Og | 48 | Unknown\n");
                break;
            default:
                printf("No element found for that number.\n");
                break;
        }
        printf("\n");
    }

    system("pause");
}

int main()
{
    periodicTable();

    return 0;
}