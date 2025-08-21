//Falcon2-11B DATASET v1.0 Category: Periodic Table Quiz ; Style: energetic
#include <stdio.h>
#include <stdbool.h>

// Define the periodic table
const char* elements[] = {"Hydrogen", "Helium", "Lithium", "Beryllium", "Boron", "Carbon", "Nitrogen", "Oxygen", "Fluorine", "Neon", "Sodium", "Magnesium", "Aluminum", "Silicon", "Phosphorus", "Sulfur", "Chlorine", "Argon", "Potassium", "Calcium", "Scandium", "Titanium", "Vanadium", "Chromium", "Manganese", "Iron", "Cobalt", "Nickel", "Copper", "Zinc", "Gallium", "Germanium", "Arsenic", "Selenium", "Bromine", "Krypton", "Rubidium", "Strontium", "Yttrium", "Zirconium", "Niobium", "Molybdenum", "Technetium", "Ruthenium", "Rhodium", "Palladium", "Silver", "Cadmium", "Indium", "Tin", "Antimony", "Tellurium", "Iodine", "Xenon", "Cesium", "Barium", "Lanthanum", "Cerium", "Praseodymium", "Neodymium", "Promethium", "Samarium", "Europium", "Gadolinium", "Terbium", "Dysprosium", "Holmium", "Erbium", "Thulium", "Ytterbium", "Lutetium", "Hafnium", "Tantalum", "Tungsten", "Rhenium", "Osmium", "Iridium", "Platinum", "Gold", "Mercury", "Thallium", "Lead", "Bismuth", "Polonium", "Astatine", "Radon", "Francium", "Radium", "Actinium", "Thorium", "Protactinium", "Uranium", "Neptunium", "Plutonium", "Americium", "Curium", "Berkelium", "Californium", "Einsteinium", "Fermium", "Mendelevium", "Nobelium", "Lawrencium", "Rutherfordium", "Dubnium", "Seaborgium", "Bohrium", "Hassium", "Meitnerium", "Darmstadtium", "Roentgenium", "Copernicium", "Nihonium", "Flerovium", "Moscovium", "Livermorium", "Tennessine", "Oganesson"};
int num_elements = sizeof(elements) / sizeof(char*);

// Function to ask the user a question and check their answer
void quiz_question(const char* question, bool correct_answer) {
    printf("%s\n", question);
    printf("A) ");
    for (int i = 0; i < num_elements; i++) {
        if (strcmp(elements[i], correct_answer) == 0) {
            printf("%s ", elements[i]);
        }
    }
    printf("\nB) ");
    for (int i = 0; i < num_elements; i++) {
        if (strcmp(elements[i], correct_answer) == 0) {
            printf("%s ", elements[i]);
        }
    }
    printf("\nC) ");
    for (int i = 0; i < num_elements; i++) {
        if (strcmp(elements[i], correct_answer) == 0) {
            printf("%s ", elements[i]);
        }
    }
    printf("\nD) ");
    for (int i = 0; i < num_elements; i++) {
        if (strcmp(elements[i], correct_answer) == 0) {
            printf("%s ", elements[i]);
        }
    }
    printf("\n\nEnter your answer: ");
    char user_answer[100];
    scanf("%s", user_answer);
    printf("Your answer: %s\n", user_answer);
    if (strcmp(user_answer, correct_answer) == 0) {
        printf("Correct!\n");
    } else {
        printf("Incorrect!\n");
    }
}

int main() {
    quiz_question("What element has the symbol H?", "Hydrogen");
    quiz_question("What element has the symbol He?", "Helium");
    quiz_question("What element has the symbol Li?", "Lithium");
    // Add more quiz questions here

    return 0;
}