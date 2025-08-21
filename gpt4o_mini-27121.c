//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: intelligent
#include <stdio.h>
#include <string.h>

#define MAX_ELEMENTS 118
#define ANSWER_LENGTH 50

const char *elements[MAX_ELEMENTS][2] = {
    {"H", "Hydrogen"}, {"He", "Helium"}, {"Li", "Lithium"}, {"Be", "Beryllium"},
    {"B", "Boron"}, {"C", "Carbon"}, {"N", "Nitrogen"}, {"O", "Oxygen"},
    {"F", "Fluorine"}, {"Ne", "Neon"}, {"Na", "Sodium"}, {"Mg", "Magnesium"},
    {"Al", "Aluminum"}, {"Si", "Silicon"}, {"P", "Phosphorus"}, {"S", "Sulfur"},
    {"Cl", "Chlorine"}, {"Ar", "Argon"}, {"K", "Potassium"}, {"Ca", "Calcium"},
    {"Sc", "Scandium"}, {"Ti", "Titanium"}, {"V", "Vanadium"}, {"Cr", "Chromium"},
    {"Mn", "Manganese"}, {"Fe", "Iron"}, {"Co", "Cobalt"}, {"Ni", "Nickel"},
    {"Cu", "Copper"}, {"Zn", "Zinc"}, {"Ga", "Gallium"}, {"Ge", "Germanium"},
    {"As", "Arsenic"}, {"Se", "Selenium"}, {"Br", "Bromine"}, {"Kr", "Krypton"},
    {"Rb", "Rubidium"}, {"Sr", "Strontium"}, {"Y", "Yttrium"}, {"Zr", "Zirconium"},
    {"Nb", "Niobium"}, {"Mo", "Molybdenum"}, {"Tc", "Technetium"}, {"Ru", "Ruthenium"},
    {"Rh", "Rhodium"}, {"Pd", "Palladium"}, {"Ag", "Silver"}, {"Cd", "Cadmium"},
    {"In", "Indium"}, {"Sn", "Tin"}, {"Sb", "Antimony"}, {"Te", "Tellurium"},
    {"I", "Iodine"}, {"Xe", "Xenon"}, {"Cs", "Cesium"}, {"Ba", "Barium"},
    {"La", "Lanthanum"}, {"Ce", "Cerium"}, {"Pr", "Praseodymium"}, {"Nd", "Neodymium"},
    {"Pm", "Promethium"}, {"Sm", "Samarium"}, {"Eu", "Europium"}, {"Gd", "Gadolinium"},
    {"Tb", "Terbium"}, {"Dy", "Dysprosium"}, {"Ho", "Holmium"}, {"Er", "Erbium"},
    {"Tm", "Thulium"}, {"Yb", "Ytterbium"}, {"Lu", "Lutetium"}, {"Hf", "Hafnium"},
    {"Ta", "Tantalum"}, {"W", "Tungsten"}, {"Re", "Rhenium"}, {"Os", "Osmium"},
    {"Ir", "Iridium"}, {"Pt", "Platinum"}, {"Au", "Gold"}, {"Hg", "Mercury"},
    {"Tl", "Thallium"}, {"Pb", "Lead"}, {"Bi", "Bismuth"}, {"Po", "Polonium"},
    {"At", "Astatine"}, {"Rn", "Radon"}, {"Fr", "Francium"}, {"Ra", "Radium"},
    {"Ac", "Actinium"}, {"Th", "Thorium"}, {"Pa", "Protactinium"}, {"U", "Uranium"},
    {"Np", "Neptunium"}, {"Pu", "Plutonium"}, {"Am", "Americium"}, {"Cm", "Curium"},
    {"Bk", "Berkelium"}, {"Cf", "Californium"}, {"Es", "Einsteinium"}, {"Fm", "Fermium"},
    {"Md", "Mendelevium"}, {"No", "Nobelium"}, {"Lr", "Lawrencium"}, {"Rf", "Rutherfordium"},
    {"Db", "Dubnium"}, {"Sg", "Seaborgium"}, {"Bh", "Bohrium"}, {"Hs", "Hassium"},
    {"Mt", "Meitnerium"}, {"Ds", "Darmstadtium"}, {"Rg", "Roentgenium"}, {"Cn", "Copernicium"},
    {"Nh", "Nihonium"}, {"Fl", "Flerovium"}, {"Mc", "Moscovium"}, {"Lv", "Livermorium"},
    {"Ts", "Tennessine"}, {"Og", "Oganesson"}
};

void printWelcome() {
    printf("Welcome to the C Periodic Table Quiz!\n");
    printf("Try to guess the name of the chemical element from its symbol!\n");
    printf("You can type 'exit' to quit at any time.\n");
}

int main() {
    char userAnswer[ANSWER_LENGTH];
    int score = 0;
    int totalQuestions = 5;
    int askedQuestions[totalQuestions];

    printWelcome();

    for (int i = 0; i < totalQuestions; i++) {
        askedQuestions[i] = -1; // Initialize the askedQuestions array
    }

    for (int i = 0; i < totalQuestions; i++) {
        int questionIndex;

        // Select a unique questionIndex
        do {
            questionIndex = rand() % MAX_ELEMENTS; 
        } while (askedQuestions[questionIndex % totalQuestions] != -1);
        
        askedQuestions[questionIndex % totalQuestions] = 1;

        printf("\nQuestion %d: What is the name of the element with symbol '%s'? ", 
               i + 1, elements[questionIndex][0]);

        // Get user input
        fgets(userAnswer, ANSWER_LENGTH, stdin);
        userAnswer[strcspn(userAnswer, "\n")] = 0; // Remove newline character

        // Exit condition
        if (strcmp(userAnswer, "exit") == 0) {
            printf("Thank you for playing!\n");
            return 0;
        }

        // Check answer
        if (strcasecmp(userAnswer, elements[questionIndex][1]) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect! The correct answer is '%s'.\n", elements[questionIndex][1]);
        }
    }

    printf("\nQuiz finished! Your score: %d out of %d\n", score, totalQuestions);
    return 0;
}