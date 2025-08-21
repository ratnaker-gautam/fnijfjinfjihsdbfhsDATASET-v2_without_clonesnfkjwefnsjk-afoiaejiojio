//Code Llama-13B DATASET v1.0 Category: Periodic Table Quiz ; Style: visionary
/*
 * C Periodic Table Quiz Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_ANSWERS 5

// Structure to store information about each question
struct question {
    char element[20];
    char symbol[10];
    int atomic_number;
    char name[20];
    char answer[MAX_ANSWERS][20];
    int correct_answer;
};

// Function to print a question
void print_question(struct question *q) {
    printf("What is the symbol and name of the element with the atomic number %d?\n", q->atomic_number);
    printf("A) %s (%s)\n", q->symbol, q->name);
    printf("B) %s (%s)\n", q->answer[0], q->name);
    printf("C) %s (%s)\n", q->answer[1], q->name);
    printf("D) %s (%s)\n", q->answer[2], q->name);
    printf("E) %s (%s)\n", q->answer[3], q->name);
}

// Function to check the answer
int check_answer(struct question *q, char *answer) {
    if (strcmp(answer, q->symbol) == 0) {
        return 1;
    } else {
        return 0;
    }
}

// Main function
int main() {
    // Initialize the random seed
    srand(time(NULL));

    // Declare an array of questions
    struct question questions[MAX_QUESTIONS];

    // Populate the questions array with data
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        // Set the element, symbol, atomic number, and name
        strcpy(questions[i].element, "Hydrogen");
        strcpy(questions[i].symbol, "H");
        questions[i].atomic_number = 1;
        strcpy(questions[i].name, "Hydrogen");

        // Set the answers
        strcpy(questions[i].answer[0], "He");
        strcpy(questions[i].answer[1], "O");
        strcpy(questions[i].answer[2], "N");
        strcpy(questions[i].answer[3], "F");
        questions[i].correct_answer = 0;
    }

    // Shuffle the questions array
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        int j = rand() % MAX_QUESTIONS;
        struct question temp = questions[i];
        questions[i] = questions[j];
        questions[j] = temp;
    }

    // Print the questions
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        print_question(&questions[i]);

        // Get the answer from the user
        char answer[20];
        printf("Enter your answer: ");
        scanf("%s", answer);

        // Check the answer
        if (check_answer(&questions[i], answer)) {
            printf("Correct!\n");
        } else {
            printf("Incorrect. The correct answer is %s.\n", questions[i].symbol);
        }

        printf("\n");
    }

    return 0;
}