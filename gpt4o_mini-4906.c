//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define BUFFER_SIZE 256

const char *elements[MAX_ELEMENTS] = {
    "Hydrogen", "Helium", "Lithium", "Beryllium", "Boron", "Carbon",
    "Nitrogen", "Oxygen", "Fluorine", "Neon", "Sodium", "Magnesium",
    "Aluminum", "Silicon", "Phosphorus", "Sulfur", "Chlorine", "Argon",
    "Potassium", "Calcium", "Scandium", "Titanium", "Vanadium", "Chromium",
    "Manganese", "Iron", "Cobalt", "Nickel", "Copper", "Zinc", "Gallium",
    "Germanium", "Arsenic", "Selenium", "Bromine", "Krypton", "Rubidium",
    "Strontium", "Yttrium", "Zirconium", "Niobium", "Molybdenum", "Technetium",
    "Ruthenium", "Rhodium", "Palladium", "Silver", "Cadmium", "Indium",
    "Tin", "Antimony", "Tellurium", "Iodine", "Xenon", "Cesium", "Barium",
    "Lanthanum", "Cerium", "Praseodymium", "Neodymium", "Promethium", "Samarium",
    "Europium", "Gadolinium", "Terbium", "Dysprosium", "Holmium", "Erbium",
    "Thulium", "Ytterbium", "Lutetium", "Hafnium", "Tantalum", "Tungsten",
    "Rhenium", "Osmium", "Iridium", "Platinum", "Gold", "Mercury",
    "Thallium", "Lead", "Bismuth", "Polonium", "Astatine", "Radon",
    "Francium", "Radium", "Actinium", "Thorium", "Protactinium", "Uranium",
    "Neptunium", "Plutonium", "Americium", "Curium", "Berkelium", "Californium",
    "Einsteinium", "Fermium", "Mendelevium", "Nobelium", "Lawrencium",
    "Rutherfordium", "Dubnium", "Seaborgium", "Bohrium", "Hassium",
    "Meitnerium", "Darmstadtium", "Roentgenium", "Copernicium", "Nihonium",
    "Flerovium", "Moscovium", "Livermorium", "Tennessine", "Oganesson"
};

void printWelcomeMessage() {
    printf("Welcome to the Wacky Periodic Table Quiz!\n");
    printf("Let's see how well you know your elements!\n");
    printf("The only thing at risk here is your pride!\n\n");
    printf("Press Enter to start...\n");
    getchar();
}

void askQuestion(int elementIndex) {
    char answer[BUFFER_SIZE];
    printf("What is the chemical symbol for %s? ", elements[elementIndex]);
    fgets(answer, BUFFER_SIZE, stdin);
    answer[strcspn(answer, "\n")] = 0; // Remove newline character

    // Simple mapping of chemical symbols
    const char *symbols[MAX_ELEMENTS] = {
        "H", "He", "Li", "Be", "B", "C", "N", "O", "F", "Ne", "Na", "Mg",
        "Al", "Si", "P", "S", "Cl", "Ar", "K", "Ca", "Sc", "Ti", "V", "Cr",
        "Mn", "Fe", "Co", "Ni", "Cu", "Zn", "Ga", "Ge", "As", "Se", "Br",
        "Kr", "Rb", "Sr", "Y", "Zr", "Nb", "Mo", "Tc", "Ru", "Rh", "Pd",
        "Ag", "Cd", "In", "Sn", "Sb", "Te", "I", "Xe", "Cs", "Ba", "La",
        "Ce", "Pr", "Nd", "Pm", "Sm", "Eu", "Gd", "Tb", "Dy", "Ho", "Er",
        "Tm", "Yb", "Lu", "Hf", "Ta", "W", "Re", "Os", "Ir", "Pt", "Au",
        "Hg", "Tl", "Pb", "Bi", "Po", "At", "Rn", "Fr", "Ra", "Ac", "Th",
        "Pa", "U", "Np", "Pu", "Am", "Cm", "Bk", "Cf", "Es", "Fm", "Md",
        "No", "Lr", "Rf", "Db", "Sg", "Bh", "Hs", "Mt", "Rg", "Cn", "Nh",
        "Fl", "Mc", "Lv", "Ts", "Og"
    };

    if (strcasecmp(answer, symbols[elementIndex]) == 0) {
        printf("Bingo! You got it right! 🎉\n\n");
    } else {
        printf("Oops! The correct answer is: %s\n\n", symbols[elementIndex]);
    }
}

int main() {
    int score = 0;
    int numQuestions = 5;
    
    printWelcomeMessage();
    srand(time(NULL)); // Seed the random number generator

    for (int i = 0; i < numQuestions; i++) {
        int elementIndex = rand() % MAX_ELEMENTS; // Select a random element
        askQuestion(elementIndex);
        score++;
    }

    printf("Thank you for playing! Your score: %d out of %d.\n", score, numQuestions);
    if (score == numQuestions) {
        printf("Congratulations! You're the Einstein of Elements! 🏆\n");
    } else {
        printf("Don't worry! Even the best chemists need to brush up! 🧪\n");
    }

    printf("Press Enter to exit...\n");
    getchar();
    return 0;
}