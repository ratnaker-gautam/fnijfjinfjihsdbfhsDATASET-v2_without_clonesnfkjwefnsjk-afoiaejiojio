//Falcon2-11B DATASET v1.0 Category: Periodic Table Quiz ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_OF_ELEMENTS 118

// Global variables
int num_of_questions;
char* element_names[NUM_OF_ELEMENTS];
int* element_symbols[NUM_OF_ELEMENTS];
int* element_atomic_numbers[NUM_OF_ELEMENTS];
int* element_atomic_weights[NUM_OF_ELEMENTS];
int* element_electron_configurations[NUM_OF_ELEMENTS];
int* element_electron_shells[NUM_OF_ELEMENTS];

// Function prototypes
void initialize_data();
void print_instructions();
void print_question(int index);
void get_answer(int* answer, int index);
void print_answer(int answer, int index);
int check_answer(int answer);
int check_question_number();
void update_question_number();
int check_element_number();
void update_element_number();

// Main function
int main(int argc, char* argv[]) {
    // Initialize data
    initialize_data();

    // Print instructions
    print_instructions();

    // Start the quiz
    while (check_question_number()) {
        // Print question
        print_question(check_element_number());

        // Get answer from user
        get_answer(element_symbols[check_element_number()], check_element_number());

        // Print answer
        print_answer(element_symbols[check_element_number()], check_element_number());

        // Check answer
        if (check_answer(element_symbols[check_element_number()]) == 0) {
            // Correct answer
            printf("Correct!\n");
        } else {
            // Incorrect answer
            printf("Incorrect. The correct answer is %s.\n", element_symbols[check_element_number()]);
        }

        // Update question number
        update_question_number();
    }

    // Clean up
    free(element_names);
    free(element_symbols);
    free(element_atomic_numbers);
    free(element_atomic_weights);
    free(element_electron_configurations);
    free(element_electron_shells);

    return 0;
}

// Function to initialize data
void initialize_data() {
    // Initialize global variables
    num_of_questions = 0;

    // Initialize arrays
    for (int i = 0; i < NUM_OF_ELEMENTS; i++) {
        element_names[i] = (char*)malloc(sizeof(char) * 100);
        element_symbols[i] = (int*)malloc(sizeof(int) * 100);
        element_atomic_numbers[i] = (int*)malloc(sizeof(int) * 100);
        element_atomic_weights[i] = (int*)malloc(sizeof(int) * 100);
        element_electron_configurations[i] = (int*)malloc(sizeof(int) * 100);
        element_electron_shells[i] = (int*)malloc(sizeof(int) * 100);
    }

    // Load data from external file
    FILE* file = fopen("elements.txt", "r");
    if (file!= NULL) {
        char line[1000];
        while (fgets(line, sizeof(line), file)) {
            // Parse data from line
            char* token = strtok(line, " ");
            int index = 0;
            while (token!= NULL) {
                // Store element name
                strcpy(element_names[index], token);
                token = strtok(NULL, " ");
                // Store element symbol
                element_symbols[index][0] = atoi(token);
                token = strtok(NULL, " ");
                // Store element atomic number
                element_atomic_numbers[index][0] = atoi(token);
                token = strtok(NULL, " ");
                // Store element atomic weight
                element_atomic_weights[index][0] = atoi(token);
                token = strtok(NULL, " ");
                // Store element electron configuration
                int config[10];
                for (int j = 0; j < 10; j++) {
                    config[j] = atoi(token);
                    token = strtok(NULL, " ");
                }
                strcpy(element_electron_configurations[index], config);
                token = strtok(NULL, " ");
                // Store element electron shells
                int shells[5];
                for (int j = 0; j < 5; j++) {
                    shells[j] = atoi(token);
                    token = strtok(NULL, " ");
                }
                strcpy(element_electron_shells[index], shells);
                index++;
            }
        }
        fclose(file);
    } else {
        printf("Error opening file 'elements.txt'!\n");
    }
}

// Function to print instructions
void print_instructions() {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("In this quiz, you will be asked a series of questions about the elements of the Periodic Table.\n");
    printf("Each question will have a corresponding answer that you will need to enter.\n");
    printf("To exit the quiz, simply type 'q' and press enter.\n");
    printf("Good luck!\n");
}

// Function to print question
void print_question(int index) {
    printf("Question %d: What is the element symbol for element %s?\n", num_of_questions, element_names[index]);
}

// Function to get answer
void get_answer(int* answer, int index) {
    printf("Enter the element symbol for element %s: ", element_names[index]);
    scanf("%d", answer);
}

// Function to print answer
void print_answer(int answer, int index) {
    printf("The correct answer is %s.\n", element_symbols[index]);
}

// Function to check answer
int check_answer(int answer) {
    if (answer == element_symbols[check_element_number()]) {
        return 0;
    } else {
        return 1;
    }
}

// Function to check question number
int check_question_number() {
    return num_of_questions;
}

// Function to update question number
void update_question_number() {
    num_of_questions++;
}

// Function to check element number
int check_element_number() {
    return num_of_questions - 1;
}

// Function to update element number
void update_element_number() {
    check_element_number();
}