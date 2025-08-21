//Code Llama-13B DATASET v1.0 Category: Periodic Table Quiz ; Style: happy
#include <stdio.h>
    #include <stdlib.h>
    #include <time.h>

    #define NUM_QUESTIONS 10
    #define MAX_ANSWERS 4

    // Structure to represent a question and its options
    typedef struct {
        char question[256];
        char options[MAX_ANSWERS][256];
        int correct_answer;
    } question;

    // Function to shuffle the options of a question
    void shuffle_options(question *q) {
        int i, j;
        char temp[256];

        for (i = 0; i < MAX_ANSWERS; i++) {
            j = rand() % MAX_ANSWERS;
            strcpy(temp, q->options[i]);
            strcpy(q->options[i], q->options[j]);
            strcpy(q->options[j], temp);
        }
    }

    // Function to display a question and its options
    void display_question(question *q) {
        int i;

        printf("%s\n", q->question);
        for (i = 0; i < MAX_ANSWERS; i++) {
            printf("%d. %s\n", i + 1, q->options[i]);
        }
    }

    // Function to check if the user's answer is correct
    int check_answer(question *q, int answer) {
        return (q->correct_answer == answer);
    }

    // Main function
    int main() {
        int i, j;
        question questions[NUM_QUESTIONS];

        // Initialize the questions
        for (i = 0; i < NUM_QUESTIONS; i++) {
            questions[i].correct_answer = rand() % MAX_ANSWERS;
            sprintf(questions[i].question, "What is the atomic number of the %s element?", "Hydrogen");
            for (j = 0; j < MAX_ANSWERS; j++) {
                sprintf(questions[i].options[j], "%d", j + 1);
            }
            shuffle_options(&questions[i]);
        }

        // Display the questions and options
        for (i = 0; i < NUM_QUESTIONS; i++) {
            display_question(&questions[i]);
            int answer = 0;
            scanf("%d", &answer);
            if (check_answer(&questions[i], answer)) {
                printf("Correct!\n");
            } else {
                printf("Wrong!\n");
            }
        }

        return 0;
    }