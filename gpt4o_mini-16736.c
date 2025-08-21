//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118 // Maximum number of elements in the periodic table
#define NAME_LENGTH 50   // Maximum length of element names

// Structure to hold information about each element
typedef struct {
    char name[NAME_LENGTH];
    char symbol[3];
    int atomicNumber;
    double atomicWeight;
} Element;

// Function prototypes
void initializePeriodicTable(Element elements[]);
void quizUser(Element elements[], int numQuestions);
void getRandomQuestions(Element elements[], int numQuestions, int *indices, int numElements);
void askQuestion(Element element);
void displayScore(int score, int totalQuestions);

int main() {
    Element elements[MAX_ELEMENTS];
    int numQuestions = 5; // Number of questions in the quiz

    // Initialize the periodic table elements
    initializePeriodicTable(elements);

    // Start the quiz
    quizUser(elements, numQuestions);

    return 0;
}

// Function to initialize the periodic table elements
void initializePeriodicTable(Element elements[]) {
    // Sample data to initialize elements (in a real implementation, this data could be read from a file)
    strcpy(elements[0].name, "Hydrogen");
    strcpy(elements[0].symbol, "H");
    elements[0].atomicNumber = 1;
    elements[0].atomicWeight = 1.008;

    strcpy(elements[1].name, "Helium");
    strcpy(elements[1].symbol, "He");
    elements[1].atomicNumber = 2;
    elements[1].atomicWeight = 4.0026;

    // ... Add more elements as needed ...
    
    strcpy(elements[2].name, "Lithium");
    strcpy(elements[2].symbol, "Li");
    elements[2].atomicNumber = 3;
    elements[2].atomicWeight = 6.94;

    strcpy(elements[3].name, "Beryllium");
    strcpy(elements[3].symbol, "Be");
    elements[3].atomicNumber = 4;
    elements[3].atomicWeight = 9.0122;

    strcpy(elements[4].name, "Boron");
    strcpy(elements[4].symbol, "B");
    elements[4].atomicNumber = 5;
    elements[4].atomicWeight = 10.81;

    // Continue to add all necessary elements up to element 118...
    // For this example, we will limit our quiz to the first five elements.
}

// Function to conduct the quiz
void quizUser(Element elements[], int numQuestions) {
    int score = 0;
    int indices[MAX_ELEMENTS];
    
    // Seed the random number generator
    srand(time(NULL));

    // Get random questions
    getRandomQuestions(elements, numQuestions, indices, MAX_ELEMENTS);
    
    // Ask the questions
    for (int i = 0; i < numQuestions; i++) {
        askQuestion(elements[indices[i]]);
        int answer;
        printf("Enter the atomic number of %s: ", elements[indices[i]].name);
        scanf("%d", &answer);

        if (answer == elements[indices[i]].atomicNumber) {
            printf("Correct!\n\n");
            score++;
        } else {
            printf("Incorrect. The correct answer is %d.\n\n", elements[indices[i]].atomicNumber);
        }
    }

    // Display final score
    displayScore(score, numQuestions);
}

// Function to get random questions
void getRandomQuestions(Element elements[], int numQuestions, int *indices, int numElements) {
    for (int i = 0; i < numQuestions; i++) {
        int randomIndex;
        int isUnique = 0;

        // Ensure unique questions
        while (!isUnique) {
            randomIndex = rand() % numElements;
            isUnique = 1;

            // Check if the index is already chosen
            for (int j = 0; j < i; j++) {
                if (indices[j] == randomIndex) {
                    isUnique = 0;
                    break;
                }
            }
        }
        indices[i] = randomIndex;
    }
}

// Function to ask quiz question
void askQuestion(Element element) {
    printf("What is the atomic number of %s? ", element.name);
}

// Function to display the final score
void displayScore(int score, int totalQuestions) {
    printf("You scored %d out of %d.\n", score, totalQuestions);
    double percentage = ((double)score / totalQuestions) * 100;
    printf("Your score percentage: %.2f%%\n", percentage);
}