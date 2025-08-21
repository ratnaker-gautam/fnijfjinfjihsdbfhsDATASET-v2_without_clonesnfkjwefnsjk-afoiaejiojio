//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define MAX_QUESTION_LENGTH 100
#define NUMBER_OF_QUESTIONS 10

typedef struct {
    char name[20];
    char symbol[3];
    int atomic_number;
} Element;

Element periodic_table[MAX_ELEMENTS] = {
    {"Hydrogen", "H", 1}, {"Helium", "He", 2}, {"Lithium", "Li", 3}, {"Beryllium", "Be", 4},
    {"Boron", "B", 5}, {"Carbon", "C", 6}, {"Nitrogen", "N", 7}, {"Oxygen", "O", 8},
    {"Fluorine", "F", 9}, {"Neon", "Ne", 10}, {"Sodium", "Na", 11}, {"Magnesium", "Mg", 12},
    {"Aluminium", "Al", 13}, {"Silicon", "Si", 14}, {"Phosphorus", "P", 15}, {"Sulfur", "S", 16},
    {"Chlorine", "Cl", 17}, {"Argon", "Ar", 18}, {"Potassium", "K", 19}, {"Calcium", "Ca", 20},
    {"Scandium", "Sc", 21}, {"Titanium", "Ti", 22}, {"Vanadium", "V", 23}, {"Chromium", "Cr", 24},
    {"Manganese", "Mn", 25}, {"Iron", "Fe", 26}, {"Cobalt", "Co", 27}, {"Nickel", "Ni", 28},
    {"Copper", "Cu", 29}, {"Zinc", "Zn", 30}, {"Gallium", "Ga", 31}, {"Germanium", "Ge", 32},
    {"Arsenic", "As", 33}, {"Selenium", "Se", 34}, {"Bromine", "Br", 35}, {"Krypton", "Kr", 36},
    {"Rubidium", "Rb", 37}, {"Strontium", "Sr", 38}, {"Yttrium", "Y", 39}, {"Zirconium", "Zr", 40},
    {"Niobium", "Nb", 41}, {"Molybdenum", "Mo", 42}, {"Technetium", "Tc", 43}, {"Ruthenium", "Ru", 44},
    {"Rhodium", "Rh", 45}, {"Palladium", "Pd", 46}, {"Silver", "Ag", 47}, {"Cadmium", "Cd", 48},
    {"Indium", "In", 49}, {"Tin", "Sn", 50}, {"Antimony", "Sb", 51}, {"Tellurium", "Te", 52},
    {"Iodine", "I", 53}, {"Xenon", "Xe", 54}, {"Cesium", "Cs", 55}, {"Barium", "Ba", 56},
    {"Lanthanum", "La", 57}, {"Cerium", "Ce", 58}, {"Praseodymium", "Pr", 59}, {"Neodymium", "Nd", 60},
    {"Promethium", "Pm", 61}, {"Samarium", "Sm", 62}, {"Europium", "Eu", 63}, {"Gadolinium", "Gd", 64},
    {"Terbium", "Tb", 65}, {"Dysprosium", "Dy", 66}, {"Holmium", "Ho", 67}, {"Erbium", "Er", 68},
    {"Thulium", "Tm", 69}, {"Ytterbium", "Yb", 70}, {"Lutetium", "Lu", 71}, {"Hafnium", "Hf", 72},
    {"Tantalum", "Ta", 73}, {"Tungsten", "W", 74}, {"Rhenium", "Re", 75}, {"Osmium", "Os", 76},
    {"Iridium", "Ir", 77}, {"Platinum", "Pt", 78}, {"Gold", "Au", 79}, {"Mercury", "Hg", 80},
    {"Thallium", "Tl", 81}, {"Lead", "Pb", 82}, {"Bismuth", "Bi", 83}, {"Polonium", "Po", 84},
    {"Astatine", "At", 85}, {"Radon", "Rn", 86}, {"Francium", "Fr", 87}, {"Radium", "Ra", 88},
    {"Actinium", "Ac", 89}, {"Thorium", "Th", 90}, {"Protactinium", "Pa", 91}, {"Uranium", "U", 92},
    {"Neptunium", "Np", 93}, {"Plutonium", "Pu", 94}, {"Curium", "Cm", 95}, {"Berkelium", "Bk", 96},
    {"Californium", "Cf", 97}, {"Einsteinium", "Es", 98}, {"Fermium", "Fm", 99}, {"Mendelevium", "Md", 100},
    {"Nobelium", "No", 101}, {"Lawrencium", "Lr", 102}, {"Rutherfordium", "Rf", 103}, {"Dubnium", "Db", 104},
    {"Seaborgium", "Sg", 105}, {"Bohrium", "Bh", 106}, {"Hassium", "Hs", 107}, {"Meitnerium", "Mt", 108},
    {"Darmstadtium", "Ds", 109}, {"Roentgenium", "Rg", 110}, {"Copernicium", "Cn", 112}, {"Nihonium", "Nh", 113},
    {"Flerovium", "Fl", 114}, {"Moscovium", "Mc", 115}, {"Livermorium", "Lv", 116}, {"Tennessine", "Ts", 117},
    {"Oganesson", "Og", 118}
};

void shuffle_elements(int* indices, int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = indices[i];
        indices[i] = indices[j];
        indices[j] = temp;
    }
}

void ask_question(Element e) {
    char answer[3];
    printf("\nWhat is the symbol for %s? ", e.name);
    scanf("%2s", answer);
    if (strcmp(answer, e.symbol) == 0) {
        printf("Correct!\n");
    } else {
        printf("Wrong! The correct symbol is %s.\n", e.symbol);
    }
}

int main() {
    srand(time(NULL));
    
    int indices[MAX_ELEMENTS];
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        indices[i] = i;
    }
    
    shuffle_elements(indices, MAX_ELEMENTS);
    
    printf("Periodic Table Quiz! Answer questions by providing the chemical symbol.\n");
    
    for (int i = 0; i < NUMBER_OF_QUESTIONS; i++) {
        int random_index = indices[i % MAX_ELEMENTS];
        ask_question(periodic_table[random_index]);
    }

    printf("\nThank you for playing the Periodic Table Quiz!\n");
    return 0;
}