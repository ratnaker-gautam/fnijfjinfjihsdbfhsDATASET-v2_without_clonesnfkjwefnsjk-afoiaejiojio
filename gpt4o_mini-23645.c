//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118

typedef struct {
    char symbol[3];  // Two characters for symbol and one for null terminator
    char name[30];
    int atomicNumber;
} Element;

Element periodicTable[MAX_ELEMENTS];

// Function to initialize the periodic table with data
void initializePeriodicTable() {
    const char *names[] = {
        "Hydrogen", "Helium", "Lithium", "Beryllium", "Boron", 
        "Carbon", "Nitrogen", "Oxygen", "Fluorine", "Neon", 
        "Sodium", "Magnesium", "Aluminum", "Silicon", "Phosphorus", 
        "Sulfur", "Chlorine", "Argon", "Potassium", "Calcium", 
        "Scandium", "Titanium", "Vanadium", "Chromium", "Manganese", 
        "Iron", "Cobalt", "Nickel", "Copper", "Zinc", 
        "Gallium", "Germanium", "Arsenic", "Selenium", "Bromine", 
        "Krypton", "Rubidium", "Strontium", "Yttrium", "Zirconium", 
        "Niobium", "Molybdenum", "Technetium", "Ruthenium", "Rhodium", 
        "Palladium", "Silver", "Cadmium", "Indium", "Tin", 
        "Antimony", "Tellurium", "Iodine", "Xenon", "Cesium", 
        "Barium", "Lanthanum", "Cerium", "Praseodymium", "Neodymium", 
        "Promethium", "Samarium", "Europium", "Gadolinium", "Terbium", 
        "Dysprosium", "Holmium", "Erbium", "Thulium", "Ytterbium", 
        "Lutetium", "Hafnium", "Tantalum", "Tungsten", "Rhenium", 
        "Osmium", "Iridium", "Platinum", "Gold", "Mercury", 
        "Thallium", "Lead", "Bismuth", "Polonium", "Astatine", 
        "Radon", "Francium", "Radium", "Actinium", "Thorium", 
        "Protactinium", "Uranium", "Neptunium", "Plutonium", "Americium", 
        "Curium", "Berkelium", "Californium", "Einsteinium", "Fermium", 
        "Mendelevium", "Nobelium", "Lawrencium", "Rutherfordium", "Dubnium", 
        "Seaborgium", "Bohrium", "Hassium", "Meitnerium", "Darmstadtium", 
        "Roentgenium", "Copernicium", "Nihonium", "Flerovium", "Moscovium", 
        "Livermorium", "Tennessine", "Oganesson"
    };

    const char *symbols[] = {
        "H", "He", "Li", "Be", "B", 
        "C", "N", "O", "F", "Ne", 
        "Na", "Mg", "Al", "Si", "P", 
        "S", "Cl", "Ar", "K", "Ca", 
        "Sc", "Ti", "V", "Cr", "Mn", 
        "Fe", "Co", "Ni", "Cu", "Zn", 
        "Ga", "Ge", "As", "Se", "Br", 
        "Kr", "Rb", "Sr", "Y", "Zr", 
        "Nb", "Mo", "Tc", "Ru", "Rh", 
        "Pd", "Ag", "Cd", "In", "Sn", 
        "Sb", "Te", "I", "Xe", "Cs", 
        "Ba", "La", "Ce", "Pr", "Nd", 
        "Pm", "Sm", "Eu", "Gd", "Tb", 
        "Dy", "Ho", "Er", "Tm", "Yb", 
        "Lu", "Hf", "Ta", "W", "Re", 
        "Os", "Ir", "Pt", "Au", "Hg", 
        "Tl", "Pb", "Bi", "Po", "At", 
        "Rn", "Fr", "Ra", "Ac", "Th", 
        "Pa", "U", "Np", "Pu", "Am", 
        "Cm", "Bk", "Cf", "Es", "Fm", 
        "Md", "No", "Lr", "Rf", "Db", 
        "Sg", "Bh", "Hs", "Mt", "Ds", 
        "Rg", "Cn", "Nh", "Fl", "Mc", 
        "Lv", "Ts", "Og"
    };

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        strncpy(periodicTable[i].name, names[i], sizeof(periodicTable[i].name));
        strncpy(periodicTable[i].symbol, symbols[i], sizeof(periodicTable[i].symbol));
        periodicTable[i].atomicNumber = i + 1;
    }
}

// Function to ask quiz questions
void askQuestion() {
    int score = 0;
    int totalQuestions = 5;
    srand(time(NULL));

    for (int i = 0; i < totalQuestions; i++) {
        int randomIndex = rand() % MAX_ELEMENTS;
        printf("Question %d: What is the symbol of %s (atomic number %d)? ", 
                i + 1, periodicTable[randomIndex].name, periodicTable[randomIndex].atomicNumber);
        
        char answer[3];
        scanf("%2s", answer);

        if (strcasecmp(answer, periodicTable[randomIndex].symbol) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect! The correct answer is %s.\n", periodicTable[randomIndex].symbol);
        }
    }
    
    printf("\nQuiz Finished! Your score: %d out of %d\n", score, totalQuestions);
}

// Function to display menu
void displayMenu() {
    printf("\nWelcome to the Periodic Table Quiz!\n");
    printf("Choose an option:\n");
    printf("1. Start Quiz\n");
    printf("2. Exit\n");
}

// Main function
int main() {
    initializePeriodicTable();
    
    int choice;
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                askQuestion();
                break;
            case 2:
                printf("Thank you for participating. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 2);
    
    return 0;
}