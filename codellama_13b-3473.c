//Code Llama-13B DATASET v1.0 Category: Periodic Table Quiz ; Style: rigorous
// Periodic Table Quiz Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_QUESTIONS 10
#define MAX_ANSWER_LEN 10

// Struct for storing questions and answers
typedef struct {
    char question[MAX_ANSWER_LEN];
    char answer[MAX_ANSWER_LEN];
} question_t;

// Function to print a question and get the user's answer
int get_user_answer(question_t *q) {
    printf("%s ", q->question);
    char answer[MAX_ANSWER_LEN];
    scanf("%s", answer);
    return strcmp(answer, q->answer) == 0;
}

// Function to shuffle an array of questions
void shuffle(question_t *arr, int n) {
    for (int i = 0; i < n; i++) {
        int j = rand() % (n - i) + i;
        question_t temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

// Function to generate a random question and answer
void generate_question(question_t *q) {
    char element[MAX_ANSWER_LEN];
    char question[MAX_ANSWER_LEN];
    char answer[MAX_ANSWER_LEN];

    // Generate a random element name
    strcpy(element, "H");
    element[0] = 'A' + rand() % 10;

    // Generate a random question
    strcpy(question, "What is the chemical symbol for ");
    strcat(question, element);
    strcat(question, "?");

    // Generate a random answer
    strcpy(answer, element);

    // Assign the question and answer to the struct
    strcpy(q->question, question);
    strcpy(q->answer, answer);
}

// Function to run the quiz
void run_quiz() {
    // Initialize an array of questions
    question_t questions[NUM_QUESTIONS];

    // Generate questions and answers
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        generate_question(&questions[i]);
    }

    // Shuffle the questions
    shuffle(questions, NUM_QUESTIONS);

    // Print the questions and get the user's answers
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        if (get_user_answer(&questions[i])) {
            printf("Correct!\n");
        } else {
            printf("Incorrect. The correct answer is %s\n", questions[i].answer);
        }
    }
}

int main() {
    srand(time(NULL));
    run_quiz();
    return 0;
}