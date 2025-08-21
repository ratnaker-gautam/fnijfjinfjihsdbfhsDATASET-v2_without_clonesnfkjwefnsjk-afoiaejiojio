//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define MAX_QUESTION_LENGTH 200
#define MAX_ANSWER_LENGTH 100
#define MAX_NAME_LENGTH 100

struct Element {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_NAME_LENGTH];
    int atomic_number;
    int atomic_weight;
};

struct Question {
    char question[MAX_QUESTION_LENGTH];
    int answer;
};

int main() {
    srand(time(NULL));

    struct Element elements[NUM_ELEMENTS];
    struct Question questions[NUM_ELEMENTS];

    // Populate the elements array
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        sprintf(elements[i].name, "Element %d", i + 1);
        sprintf(elements[i].symbol, "E%d", i + 1);
        elements[i].atomic_number = i + 1;
        elements[i].atomic_weight = i * 10;
    }

    // Populate the questions array
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        char question_buffer[MAX_QUESTION_LENGTH];
        sprintf(question_buffer, "What is the symbol for element %s? ", elements[i].name);
        strncpy(questions[i].question, question_buffer, MAX_QUESTION_LENGTH);
        questions[i].answer = elements[i].symbol[0];
    }

    // Shuffle the questions array
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        int j = rand() % NUM_ELEMENTS;
        struct Question temp = questions[i];
        questions[i] = questions[j];
        questions[j] = temp;
    }

    // Print the questions
    printf("Periodic Table Quiz\n");
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        printf("%d. %s\n", i + 1, questions[i].question);
    }

    // Get the user's answers
    int num_correct = 0;
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        char answer_buffer[MAX_ANSWER_LENGTH];
        printf("Enter your answer for question %d: ", i + 1);
        scanf("%s", answer_buffer);

        if (answer_buffer[0] == questions[i].answer) {
            num_correct++;
        }
    }

    // Print the results
    printf("\nYou got %d out of %d questions correct.\n", num_correct, NUM_ELEMENTS);

    return 0;
}