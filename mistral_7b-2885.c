//MISTRAL-7B DATASET v1.0 Category: Online Examination System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 5
#define MAX_NAME_LENGTH 50
#define MAX_QUESTION_LENGTH 200
#define MAX_ANSWER_LENGTH 50

typedef struct Question {
    char question[MAX_QUESTION_LENGTH];
    char options[MAX_OPTIONS][MAX_ANSWER_LENGTH];
    char answer[MAX_ANSWER_LENGTH];
} Question;

void generate_questions(Question* questions, int num_questions) {
    int i;
    char question_template[] = "Which of the following is %s?";
    char* subjects[] = {"the capital city of", "the largest country by area", "the most populous country", "the smallest prime number", "the element with atomic number"};
    char* verbs[] = {"is", "has", "contains", "weighs", "has the most electrons"};

    for (i = 0; i < num_questions; i++) {
        sprintf(questions[i].question, question_template, subjects[i % 5], verbs[i % 5]);
        int j;
        for (j = 0; j < MAX_OPTIONS; j++) {
            char option_template[] = "Option %d: %s";
            char* distractor_templates[] = {"Paris", "Russia", "China", "2", "Hydrogen"};
            int distractor = rand() % 5;
            sprintf(questions[i].options[j], option_template, j + 1, distractor_templates[distractor]);
        }
        int correct_option = rand() % MAX_OPTIONS;
        strcpy(questions[i].answer, questions[i].options[correct_option]);
    }
}

void display_question(Question question) {
    printf("\n%s\n", question.question);
    int i;
    for (i = 0; i < MAX_OPTIONS; i++) {
        printf("%d. %s\n", i + 1, question.options[i]);
    }
}

int main() {
    srand(time(NULL));
    Question questions[MAX_QUESTIONS];
    int num_questions = 10;
    generate_questions(questions, num_questions);
    int i, user_answer;
    for (i = 0; i < num_questions; i++) {
        system("clear");
        display_question(questions[i]);
        scanf("%d", &user_answer);
        if (user_answer != i + 1) {
            printf("Incorrect! The correct answer was %d.\n", i + 1);
        } else {
            printf("Correct!\n");
        }
        system("pause");
    }
    printf("Examination completed.\n");
    return 0;
}