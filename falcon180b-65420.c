//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define maximum number of questions
#define MAX_QUESTIONS 100

// Define structure for a question
typedef struct {
    char question[100];
    char answer[100];
} Question;

// Function to initialize questions
void init_questions(Question* questions) {
    int i;
    for (i = 0; i < MAX_QUESTIONS; i++) {
        sprintf(questions[i].question, "What is the symbol for element %d?", i+1);
        sprintf(questions[i].answer, "%c", 'A' + i);
    }
}

// Function to ask a question
int ask_question(Question* questions, int num_questions) {
    int i;
    int correct_answers = 0;
    for (i = 0; i < num_questions; i++) {
        printf("%s\n", questions[i].question);
        char answer[100];
        scanf("%s", answer);
        if (strcmp(answer, questions[i].answer) == 0) {
            correct_answers++;
        }
    }
    return correct_answers;
}

// Function to generate a random number of questions
int generate_questions(int max_questions) {
    return rand() % max_questions + 1;
}

int main() {
    srand(time(0));
    Question questions[MAX_QUESTIONS];
    init_questions(questions);
    int num_questions = generate_questions(MAX_QUESTIONS);
    int correct_answers = ask_question(questions, num_questions);
    printf("You got %d out of %d questions correct.\n", correct_answers, num_questions);
    return 0;
}