//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: thoughtful
// online_exam_system.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 10
#define MAX_STUDENTS 100
#define MAX_EXAM_TIME 120

// Structures to store questions and answers
typedef struct {
    char question[100];
    char options[10][100];
    char answer[100];
} Question;

typedef struct {
    char student_id[100];
    int correct_answers;
    int incorrect_answers;
    int time_taken;
} Result;

// Function to generate a random question
void generate_question(Question *q) {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_QUESTIONS; i++) {
        q->question[i] = rand() % 10 + '0';
    }
    q->question[i] = '\0';
    for (i = 0; i < MAX_ANSWERS; i++) {
        q->options[i][0] = rand() % 10 + '0';
        q->options[i][1] = '\0';
    }
    q->answer[0] = rand() % 10 + '0';
    q->answer[1] = '\0';
}

// Function to calculate the result
void calculate_result(Result *result, Question *q) {
    int i;
    for (i = 0; i < MAX_ANSWERS; i++) {
        if (strcmp(q->options[i], q->answer) == 0) {
            result->correct_answers++;
        } else {
            result->incorrect_answers++;
        }
    }
}

// Function to print the result
void print_result(Result *result) {
    printf("Your result is: %d out of %d\n", result->correct_answers, result->incorrect_answers);
}

int main() {
    Question q;
    Result result;
    int i;

    // Generate a question
    generate_question(&q);

    // Print the question
    printf("Question: %s\n", q.question);

    // Take input from the student
    for (i = 0; i < MAX_ANSWERS; i++) {
        printf("Option %d: ", i + 1);
        scanf("%s", q.options[i]);
    }

    // Calculate the result
    calculate_result(&result, &q);

    // Print the result
    print_result(&result);

    return 0;
}