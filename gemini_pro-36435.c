//GEMINI-pro DATASET v1.0 Category: Periodic Table Quiz ; Style: genious
#include <stdio.h>
#include <stdlib.h>

// Define the periodic table as a 2D array of strings
const char *periodicTable[18][18] = {
    {"H", "He"},
    {"Li", "Be", "B", "C", "N", "O", "F", "Ne"},
    {"Na", "Mg", "Al", "Si", "P", "S", "Cl", "Ar"},
    {"K", "Ca", "Sc", "Ti", "V", "Cr", "Mn", "Fe", "Co", "Ni", "Cu", "Zn"},
    {"Rb", "Sr", "Y", "Zr", "Nb", "Mo", "Tc", "Ru", "Rh", "Pd", "Ag", "Cd"},
    {"Cs", "Ba", "La", "Ce", "Pr", "Nd", "Pm", "Sm", "Eu", "Gd", "Tb", "Dy", "Ho", "Er", "Tm", "Yb", "Lu"},
    {"Fr", "Ra", "Ac", "Th", "Pa", "U", "Np", "Pu", "Am", "Cm", "Bk", "Cf", "Es", "Fm", "Md", "No", "Lw"},
    {"La", "Ce", "Pr", "Nd", "Pm", "Sm", "Eu", "Gd", "Tb", "Dy", "Ho", "Er", "Tm", "Yb", "Lu", NULL, NULL},
    {"Ac", "Th", "Pa", "U", "Np", "Pu", "Am", "Cm", "Bk", "Cf", "Es", "Fm", "Md", "No", "Lw", NULL, NULL},
    {"Hf", "Ta", "W", "Re", "Os", "Ir", "Pt", "Au", "Hg", "Tl", "Pb", "Bi", "Po", "At", "Rn"},
    {"Rf", "Db", "Sg", "Bh", "Hs", "Mt", "Ds", "Rg", "Cn", "Nh", "Fl", "Mc", "Lv", "Ts", "Og"},
    {"Fl", "Mc", "Lv", "Ts", "Og", NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL},
    {"Uut", "Uuq", "Uup", "Uuh"},
    {"Uus", "Uuo"},
    {"Uup"},
    {"Uuh"},
    {"Uus"},
    {"Uuo"},
};

// Define the periodic table groups as an array of strings
const char *periodicTableGroups[18] = {
    "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18"
};

// Define the periodic table periods as an array of strings
const char *periodicTablePeriods[7] = {
    "1", "2", "3", "4", "5", "6", "7"
};

// Get the element symbol from the periodic table
char *getElementSymbol(int group, int period) {
    return periodicTable[group][period];
}

// Get the element group from the periodic table
char *getElementGroup(int group) {
    return periodicTableGroups[group];
}

// Get the element period from the periodic table
char *getElementPeriod(int period) {
    return periodicTablePeriods[period];
}

// Print the periodic table
void printPeriodicTable() {
    for (int period = 0; period < 7; period++) {
        for (int group = 0; group < 18; group++) {
            char *elementSymbol = getElementSymbol(group, period);
            if (elementSymbol != NULL) {
                printf("%s ", elementSymbol);
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Print the periodic table
    printPeriodicTable();

    return 0;
}