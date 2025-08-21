//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define QUESTION_COUNT 10

typedef struct {
    int atomicNumber;
    char name[20];
    char symbol[3];
} Element;

Element periodicTable[MAX_ELEMENTS] = {
    {1, "Hydrogen", "H"}, {2, "Helium", "He"}, {3, "Lithium", "Li"},
    {4, "Beryllium", "Be"}, {5, "Boron", "B"}, {6, "Carbon", "C"},
    {7, "Nitrogen", "N"}, {8, "Oxygen", "O"}, {9, "Fluorine", "F"},
    {10, "Neon", "Ne"}, {11, "Sodium", "Na"}, {12, "Magnesium", "Mg"},
    {13, "Aluminium", "Al"}, {14, "Silicon", "Si"}, {15, "Phosphorus", "P"},
    {16, "Sulfur", "S"}, {17, "Chlorine", "Cl"}, {18, "Argon", "Ar"},
    {19, "Potassium", "K"}, {20, "Calcium", "Ca"}, {21, "Scandium", "Sc"},
    {22, "Titanium", "Ti"}, {23, "Vanadium", "V"}, {24, "Chromium", "Cr"},
    {25, "Manganese", "Mn"}, {26, "Iron", "Fe"}, {27, "Cobalt", "Co"},
    {28, "Nickel", "Ni"}, {29, "Copper", "Cu"}, {30, "Zinc", "Zn"},
    {31, "Gallium", "Ga"}, {32, "Germanium", "Ge"}, {33, "Arsenic", "As"},
    {34, "Selenium", "Se"}, {35, "Bromine", "Br"}, {36, "Krypton", "Kr"},
    {37, "Rubidium", "Rb"}, {38, "Strontium", "Sr"}, {39, "Yttrium", "Y"},
    {40, "Zirconium", "Zr"}, {41, "Niobium", "Nb"}, {42, "Molybdenum", "Mo"},
    {43, "Technetium", "Tc"}, {44, "Ruthenium", "Ru"}, {45, "Rhodium", "Rh"},
    {46, "Palladium", "Pd"}, {47, "Silver", "Ag"}, {48, "Cadmium", "Cd"},
    {49, "Indium", "In"}, {50, "Tin", "Sn"}, {51, "Antimony", "Sb"},
    {52, "Tellurium", "Te"}, {53, "Iodine", "I"}, {54, "Xenon", "Xe"},
    {55, "Cesium", "Cs"}, {56, "Barium", "Ba"}, {57, "Lanthanum", "La"},
    {58, "Cerium", "Ce"}, {59, "Praseodymium", "Pr"}, {60, "Neodymium", "Nd"},
    {61, "Promethium", "Pm"}, {62, "Samarium", "Sm"}, {63, "Europium", "Eu"},
    {64, "Gadolinium", "Gd"}, {65, "Terbium", "Tb"}, {66, "Dysprosium", "Dy"},
    {67, "Holmium", "Ho"}, {68, "Erbium", "Er"}, {69, "Thulium", "Tm"},
    {70, "Ytterbium", "Yb"}, {71, "Lutetium", "Lu"}, {72, "Hafnium", "Hf"},
    {73, "Tantalum", "Ta"}, {74, "Tungsten", "W"}, {75, "Rhenium", "Re"},
    {76, "Osmium", "Os"}, {77, "Iridium", "Ir"}, {78, "Platinum", "Pt"},
    {79, "Gold", "Au"}, {80, "Mercury", "Hg"}, {81, "Thallium", "Tl"},
    {82, "Lead", "Pb"}, {83, "Bismuth", "Bi"}, {84, "Polonium", "Po"},
    {85, "Astatine", "At"}, {86, "Radon", "Rn"}, {87, "Francium", "Fr"},
    {88, "Radium", "Ra"}, {89, "Actinium", "Ac"}, {90, "Thorium", "Th"},
    {91, "Protactinium", "Pa"}, {92, "Uranium", "U"}, {93, "Neptunium", "Np"},
    {94, "Plutonium", "Pu"}, {95, "Americium", "Am"}, {96, "Curium", "Cm"},
    {97, "Berkelium", "Bk"}, {98, "Californium", "Cf"}, {99, "Einsteinium", "Es"},
    {100, "Fermium", "Fm"}, {101, "Mendelevium", "Md"}, {102, "Nobelium", "No"},
    {103, "Lawrencium", "Lr"}, {104, "Rutherfordium", "Rf"}, {105, "Dubnium", "Db"},
    {106, "Seaborgium", "Sg"}, {107, "Bohrium", "Bh"}, {108, "Hassium", "Hs"},
    {109, "Meitnerium", "Mt"}, {110, "Darmstadtium", "Ds"}, {111, "Roentgenium", "Rg"},
    {112, "Copernicium", "Cn"}, {113, "Nihonium", "Nh"}, {114, "Flerovium", "Fl"},
    {115, "Moscovium", "Mc"}, {116, "Livermorium", "Lv"}, {117, "Tennessine", "Ts"},
    {118, "Oganesson", "Og"},
};

void shuffleElements(Element *elements, int n) {
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Element temp = elements[i];
        elements[i] = elements[j];
        elements[j] = temp;
    }
}

void printQuestion(Element *element) {
    printf("What is the symbol for the element with atomic number %d?\n", element->atomicNumber);
}

int main() {
    Element selectedQuestions[QUESTION_COUNT];
    int score = 0;

    // Shuffle periodic table
    shuffleElements(periodicTable, MAX_ELEMENTS);

    // Select first QUESTION_COUNT elements as questions
    for (int i = 0; i < QUESTION_COUNT; i++) {
        selectedQuestions[i] = periodicTable[i];
    }

    // Ask questions
    for (int i = 0; i < QUESTION_COUNT; i++) {
        printQuestion(&selectedQuestions[i]);
        char answer[3];
        printf("Your answer: ");
        fgets(answer, sizeof(answer), stdin);
        answer[strcspn(answer, "\n")] = 0; // Remove newline character

        if (strcasecmp(answer, selectedQuestions[i].symbol) == 0) {
            printf("Correct!\n\n");
            score++;
        } else {
            printf("Wrong! The correct answer is '%s'.\n\n", selectedQuestions[i].symbol);
        }
    }

    printf("Quiz completed! Your score: %d out of %d\n", score, QUESTION_COUNT);

    return 0;
}