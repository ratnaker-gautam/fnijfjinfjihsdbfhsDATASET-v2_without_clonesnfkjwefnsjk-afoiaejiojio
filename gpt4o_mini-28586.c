//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define a structure to hold the element details
typedef struct {
    char name[20];
    char symbol[3];
    int atomic_number;
    char category[20];
} Element;

// Function prototypes
void initialize_elements(Element elements[]);
void shuffle_elements(Element elements[], int n);
void quiz_user(Element elements[], int n);

int main() {
    // Create an array of elements
    Element elements[20];
    initialize_elements(elements);

    // Seed the random number generator
    srand(time(NULL));

    // Shuffle the elements for the quiz
    shuffle_elements(elements, 20);

    // Start the quiz
    quiz_user(elements, 20);

    return 0;
}

// Function to initialize the elements
void initialize_elements(Element elements[]) {
    strcpy(elements[0].name, "Hydrogen");
    strcpy(elements[0].symbol, "H");
    elements[0].atomic_number = 1;
    strcpy(elements[0].category, "Nonmetal");

    strcpy(elements[1].name, "Helium");
    strcpy(elements[1].symbol, "He");
    elements[1].atomic_number = 2;
    strcpy(elements[1].category, "Noble Gas");

    strcpy(elements[2].name, "Lithium");
    strcpy(elements[2].symbol, "Li");
    elements[2].atomic_number = 3;
    strcpy(elements[2].category, "Alkali Metal");

    strcpy(elements[3].name, "Beryllium");
    strcpy(elements[3].symbol, "Be");
    elements[3].atomic_number = 4;
    strcpy(elements[3].category, "Alkaline Earth Metal");

    strcpy(elements[4].name, "Boron");
    strcpy(elements[4].symbol, "B");
    elements[4].atomic_number = 5;
    strcpy(elements[4].category, "Metalloid");

    strcpy(elements[5].name, "Carbon");
    strcpy(elements[5].symbol, "C");
    elements[5].atomic_number = 6;
    strcpy(elements[5].category, "Nonmetal");

    strcpy(elements[6].name, "Nitrogen");
    strcpy(elements[6].symbol, "N");
    elements[6].atomic_number = 7;
    strcpy(elements[6].category, "Nonmetal");

    strcpy(elements[7].name, "Oxygen");
    strcpy(elements[7].symbol, "O");
    elements[7].atomic_number = 8;
    strcpy(elements[7].category, "Nonmetal");

    strcpy(elements[8].name, "Fluorine");
    strcpy(elements[8].symbol, "F");
    elements[8].atomic_number = 9;
    strcpy(elements[8].category, "Nonmetal");

    strcpy(elements[9].name, "Neon");
    strcpy(elements[9].symbol, "Ne");
    elements[9].atomic_number = 10;
    strcpy(elements[9].category, "Noble Gas");

    strcpy(elements[10].name, "Sodium");
    strcpy(elements[10].symbol, "Na");
    elements[10].atomic_number = 11;
    strcpy(elements[10].category, "Alkali Metal");

    strcpy(elements[11].name, "Magnesium");
    strcpy(elements[11].symbol, "Mg");
    elements[11].atomic_number = 12;
    strcpy(elements[11].category, "Alkaline Earth Metal");

    strcpy(elements[12].name, "Aluminum");
    strcpy(elements[12].symbol, "Al");
    elements[12].atomic_number = 13;
    strcpy(elements[12].category, "Post-transition Metal");

    strcpy(elements[13].name, "Silicon");
    strcpy(elements[13].symbol, "Si");
    elements[13].atomic_number = 14;
    strcpy(elements[13].category, "Metalloid");

    strcpy(elements[14].name, "Phosphorus");
    strcpy(elements[14].symbol, "P");
    elements[14].atomic_number = 15;
    strcpy(elements[14].category, "Nonmetal");

    strcpy(elements[15].name, "Sulfur");
    strcpy(elements[15].symbol, "S");
    elements[15].atomic_number = 16;
    strcpy(elements[15].category, "Nonmetal");

    strcpy(elements[16].name, "Chlorine");
    strcpy(elements[16].symbol, "Cl");
    elements[16].atomic_number = 17;
    strcpy(elements[16].category, "Nonmetal");

    strcpy(elements[17].name, "Argon");
    strcpy(elements[17].symbol, "Ar");
    elements[17].atomic_number = 18;
    strcpy(elements[17].category, "Noble Gas");

    strcpy(elements[18].name, "Potassium");
    strcpy(elements[18].symbol, "K");
    elements[18].atomic_number = 19;
    strcpy(elements[18].category, "Alkali Metal");

    strcpy(elements[19].name, "Calcium");
    strcpy(elements[19].symbol, "Ca");
    elements[19].atomic_number = 20;
    strcpy(elements[19].category, "Alkaline Earth Metal");
}

// Function to shuffle the elements
void shuffle_elements(Element elements[], int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Element temp = elements[i];
        elements[i] = elements[j];
        elements[j] = temp;
    }
}

// Function to quiz the user
void quiz_user(Element elements[], int n) {
    int score = 0;
    int user_answer;
    char answer[3];

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked to guess the atomic number of the element using its symbol.\n");

    for (int i = 0; i < n; i++) {
        printf("\nElement: %s (%s)\n", elements[i].name, elements[i].symbol);
        printf("What is the atomic number? ");
        fgets(answer, sizeof(answer), stdin);
        user_answer = atoi(answer);

        if (user_answer == elements[i].atomic_number) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct atomic number is %d.\n", elements[i].atomic_number);
        }
    }

    printf("\nYour final score is %d out of %d.\n", score, n);
    printf("Thank you for playing!\n");
}