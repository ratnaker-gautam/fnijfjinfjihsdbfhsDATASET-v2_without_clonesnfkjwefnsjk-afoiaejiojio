//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_QUESTIONS 10
#define MAX_OPTIONS 4

typedef struct {
    char element[30];
    char symbol[5];
    int atomic_number;
    char group[20];
} Element;

Element elements[NUM_QUESTIONS] = {
    {"Hydrogen", "H", 1, "Non-metal"},
    {"Helium", "He", 2, "Noble Gas"},
    {"Lithium", "Li", 3, "Alkali Metal"},
    {"Beryllium", "Be", 4, "Alkaline Earth Metal"},
    {"Carbon", "C", 6, "Non-metal"},
    {"Nitrogen", "N", 7, "Non-metal"},
    {"Oxygen", "O", 8, "Non-metal"},
    {"Fluorine", "F", 9, "Halogen"},
    {"Neon", "Ne", 10, "Noble Gas"},
    {"Sodium", "Na", 11, "Alkali Metal"}
};

void shuffle_questions(int *order) {
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        order[i] = i; 
    }
    for (int i = NUM_QUESTIONS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = order[i];
        order[i] = order[j];
        order[j] = temp;
    }
}

void ask_question(int index, int *score) {
    printf("\nQuestion %d: What is the symbol for %s?\n", index + 1, elements[index].element);
    printf("Options:\n");
    
    // Create a set of options, including the correct answer and some wrong ones.
    char options[MAX_OPTIONS][5];
    strcpy(options[0], elements[index].symbol); // Correct answer
    for (int i = 1; i < MAX_OPTIONS; i++) {
        int randomIndex;
        do {
            randomIndex = rand() % NUM_QUESTIONS;
        } while (randomIndex == index || strcmp(options[0], elements[randomIndex].symbol) == 0);
        strcpy(options[i], elements[randomIndex].symbol);
    }
    
    // Shuffle the options
    for (int i = 0; i < MAX_OPTIONS; i++) {
        int j = rand() % MAX_OPTIONS;
        char temp[5];
        strcpy(temp, options[i]);
        strcpy(options[i], options[j]);
        strcpy(options[j], temp);
    }
    
    // Display the shuffled options
    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("%d. %s\n", i + 1, options[i]);
    }
    
    // Get user input
    int answer;
    printf("Your answer (1-%d): ", MAX_OPTIONS);
    scanf("%d", &answer);
    
    // Check if correct
    if (strcmp(options[answer - 1], elements[index].symbol) == 0) {
        printf("Correct!\n");
        (*score)++;
    } else {
        printf("Wrong! The correct answer was: %s\n", elements[index].symbol);
    }
}

int main() {
    srand(time(NULL));
    int score = 0;
    int order[NUM_QUESTIONS];

    shuffle_questions(order);
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Answer the questions about chemical elements.\n");

    for (int i = 0; i < NUM_QUESTIONS; i++) {
        ask_question(order[i], &score);
    }

    printf("\nYour final score is %d out of %d.\n", score, NUM_QUESTIONS);
    if (score == NUM_QUESTIONS) {
        printf("Congratulations! You are a Chemistry Wizard!\n");
    } else if (score > NUM_QUESTIONS / 2) {
        printf("Good job! Keep studying to become a Chemistry Master!\n");
    } else {
        printf("Don't give up! Keep learning and you'll get better!\n");
    }

    return 0;
}