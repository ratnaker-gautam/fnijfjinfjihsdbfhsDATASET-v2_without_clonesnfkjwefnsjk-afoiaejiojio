//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_ELEMENTS 10
#define MAX_QUESTION_LENGTH 200
#define MAX_OPTION_LENGTH 100

// Structure for an element
typedef struct {
    char name[30];
    char symbol[3];
    int atomicNumber;
    char description[100];
} Element;

// Function prototypes
void initializeElements(Element elements[]);
void shuffleArray(int *array, int n);
void displayQuestion(Element element);
int getUserAnswer(char options[][MAX_OPTION_LENGTH], int correctOption);

int main() {
    Element elements[NUM_ELEMENTS];
    char options[NUM_ELEMENTS][MAX_OPTION_LENGTH];
    int correctOption, userScore = 0;
    int questions[NUM_ELEMENTS];
    
    initializeElements(elements);
    
    // Initialize random seed
    srand(time(NULL));
    
    // Create an array of question indices
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        questions[i] = i;
    }
    
    // Shuffle the questions array
    shuffleArray(questions, NUM_ELEMENTS);

    printf("=============================================\n");
    printf("    Welcome to the Cyberpunk Periodic Quiz  \n");
    printf("=============================================\n");
    printf("You will answer questions about elements from the Periodic Table.\n");
    
    // Loop through shuffled questions
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        correctOption = rand() % NUM_ELEMENTS;
        
        // Prepare options
        for (int j = 0; j < NUM_ELEMENTS; j++) {
            if (j == correctOption) {
                snprintf(options[j], MAX_OPTION_LENGTH, "%s (%s)", elements[questions[i]].name, elements[questions[i]].symbol);
            } else {
                snprintf(options[j], MAX_OPTION_LENGTH, "%s (%s)", elements[questions[rand() % NUM_ELEMENTS]].name, elements[questions[rand() % NUM_ELEMENTS]].symbol);
            }
        }
        
        // Display the question
        displayQuestion(elements[questions[i]]);
        
        // Get user answer
        int answer = getUserAnswer(options, correctOption);
        
        // Evaluate answer
        if (answer == correctOption) {
            printf("Correct! You earned a point. \n\n");
            userScore++;
        } else {
            printf("Oops! The correct answer was: %s\n\n", options[correctOption]);
        }
    }
    
    printf("=============================================\n");
    printf("Your final score: %d out of %d\n", userScore, NUM_ELEMENTS);
    printf("=============================================\n");
    
    return 0;
}

// Function to initialize element data
void initializeElements(Element elements[]) {
    strcpy(elements[0].name, "Hydrogen");
    strcpy(elements[0].symbol, "H");
    elements[0].atomicNumber = 1;
    strcpy(elements[0].description, "Lightest element, used in fusion.");
    
    strcpy(elements[1].name, "Helium");
    strcpy(elements[1].symbol, "He");
    elements[1].atomicNumber = 2;
    strcpy(elements[1].description, "Noble gas, used in balloons.");
    
    strcpy(elements[2].name, "Lithium");
    strcpy(elements[2].symbol, "Li");
    elements[2].atomicNumber = 3;
    strcpy(elements[2].description, "Light metal, used in batteries.");
    
    strcpy(elements[3].name, "Beryllium");
    strcpy(elements[3].symbol, "Be");
    elements[3].atomicNumber = 4;
    strcpy(elements[3].description, "Strong alloy metal, used in aerospace.");
    
    strcpy(elements[4].name, "Boron");
    strcpy(elements[4].symbol, "B");
    elements[4].atomicNumber = 5;
    strcpy(elements[4].description, "Used in glass and detergents.");
    
    strcpy(elements[5].name, "Carbon");
    strcpy(elements[5].symbol, "C");
    elements[5].atomicNumber = 6;
    strcpy(elements[5].description, "Basis of organic life.");
    
    strcpy(elements[6].name, "Nitrogen");
    strcpy(elements[6].symbol, "N");
    elements[6].atomicNumber = 7;
    strcpy(elements[6].description, "Compounds used in fertilizers.");
    
    strcpy(elements[7].name, "Oxygen");
    strcpy(elements[7].symbol, "O");
    elements[7].atomicNumber = 8;
    strcpy(elements[7].description, "Essential for respiration.");
    
    strcpy(elements[8].name, "Fluorine");
    strcpy(elements[8].symbol, "F");
    elements[8].atomicNumber = 9;
    strcpy(elements[8].description, "Used in toothpaste and fluorides.");
    
    strcpy(elements[9].name, "Neon");
    strcpy(elements[9].symbol, "Ne");
    elements[9].atomicNumber = 10;
    strcpy(elements[9].description, "Noble gas, used in neon lights.");
}

// Function to shuffle questions
void shuffleArray(int *array, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

// Function to display question
void displayQuestion(Element element) {
    printf("Q: What is the element with atomic number %d?\n", element.atomicNumber);
}

// Function to get user answer
int getUserAnswer(char options[][MAX_OPTION_LENGTH], int correctOption) {
    int userChoice;
    printf("Choose the correct answer:\n");
    
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        printf("%d: %s\n", i, options[i]);
    }
    
    printf("Your answer (0-%d): ", NUM_ELEMENTS - 1);
    scanf("%d", &userChoice);
    
    return userChoice;
}