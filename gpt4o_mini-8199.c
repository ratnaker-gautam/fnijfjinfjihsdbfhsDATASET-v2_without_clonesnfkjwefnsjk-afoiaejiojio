//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: medieval
#include <stdio.h>
#include <string.h>

#define MAX_ELEMENTS 118

typedef struct {
    char symbol[3];
    char name[20];
    int atomicNumber;
    char category[20];
} Element;

// A questing knight must answer the riddles of the elemental beings!
void initializePeriodicTable(Element elements[]) {
    // Initialize first few elements of the periodic table
    strcpy(elements[0].symbol, "H");   strcpy(elements[0].name, "Hydrogen");   elements[0].atomicNumber = 1;   strcpy(elements[0].category, "Nonmetal");
    strcpy(elements[1].symbol, "He");  strcpy(elements[1].name, "Helium");     elements[1].atomicNumber = 2;   strcpy(elements[1].category, "Noble Gas");
    // ... You can add more elements here as per the periodic table
    strcpy(elements[2].symbol, "Li");  strcpy(elements[2].name, "Lithium");    elements[2].atomicNumber = 3;   strcpy(elements[2].category, "Alkali Metal");
    strcpy(elements[3].symbol, "Be");  strcpy(elements[3].name, "Beryllium");  elements[3].atomicNumber = 4;   strcpy(elements[3].category, "Alkaline Earth Metal");
    strcpy(elements[4].symbol, "B");   strcpy(elements[4].name, "Boron");      elements[4].atomicNumber = 5;   strcpy(elements[4].category, "Metalloid");
    // ... Continue filling until elements[117] for the full periodic table
}

// Function to present the quiz
void presentQuiz(Element elements[], int *score) {
    char answer[20];
    int questionCount = 5; // Feel free to adjust

    printf("Welcome, noble squire, to the Periodic Table Quest!\n");
    printf("Answer wisely to gain knowledge of the elements of this world.\n\n");

    for (int i = 0; i < questionCount; i++) {
        int idx = rand() % 5; // Randomly select an element from the first 5
        printf("What is the element with the symbol %s?\n", elements[idx].symbol);
        printf("Your answer: ");
        scanf("%s", answer);

        if (strcasecmp(answer, elements[idx].name) == 0) {
            printf("Correct! The wisdom of the ages flows through you.\n");
            (*score)++;
        } else {
            printf("Alas! The answer lies veiled in shadows. It is: %s\n", elements[idx].name);
        }
        printf("\n");
    }
}

// Main function to encapsulate the quest
int main() {
    Element elements[MAX_ELEMENTS];
    int score = 0;

    // Initialize the periodic table
    initializePeriodicTable(elements);
    
    // Seed the random number generator
    srand(time(NULL));
    
    // Present the quiz
    presentQuiz(elements, &score);

    // Display final score
    printf("Bravely fought, valiant hero! Your score is: %d out of %d\n", score, 5);
    printf("May your quest for knowledge never wane!\n");

    return 0;
}