//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_SUSPECTS 5
#define MAX_NUM_QUESTIONS 10

// Define a suspect structure
typedef struct suspect {
    char name[20];
    int age;
    int room;
    int is_guilty;
} suspect;

// Create an array of suspects
suspect suspects[MAX_NUM_SUSPECTS] = {
    {"Mr. Boddy", 50, 3, 0},
    {"Mr. Green", 30, 1, 0},
    {"Mr. Plum", 20, 2, 0},
    {"Mr. Scarlet", 40, 4, 0},
    {"Miss Scarlet", 25, 5, 0}
};

// Define a list of questions
char questions[MAX_NUM_QUESTIONS][50] = {
    "Did Mr. Boddy commit the crime?",
    "Was Mr. Green in the library at the time of the crime?",
    "Did Mr. Plum have a weapon in his hand?",
    "Did Mr. Scarlet have a motive for the crime?",
    "Was Miss Scarlet in the kitchen at the time of the crime?",
    "Did Mr. Boddy have any enemies?",
    "Did Mr. Green have any debts?",
    "Did Mr. Plum have any disputes?",
    "Did Mr. Scarlet have any gambling problems?",
    "Did Miss Scarlet have any secrets?"
};

// Function to generate a random question
int generate_question() {
    return rand() % MAX_NUM_QUESTIONS;
}

// Function to check if a suspect is guilty
int is_guilty(suspect *suspect) {
    return suspect->is_guilty;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random question
    int question_index = generate_question();

    // Print the question
    printf("%s\n", questions[question_index]);

    // Check if the suspect is guilty
    suspect *suspect = &suspects[0];
    if (is_guilty(suspect)) {
        printf("Suspect: %s\n", suspect->name);
    } else {
        printf("Suspect: Not guilty\n");
    }

    return 0;
}