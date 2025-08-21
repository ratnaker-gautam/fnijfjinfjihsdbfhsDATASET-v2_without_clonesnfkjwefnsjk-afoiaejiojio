//MISTRAL-7B DATASET v1.0 Category: Table Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4
#define MAX_LENGTH 100

typedef struct Question {
    char question[MAX_LENGTH];
    char options[MAX_OPTIONS][MAX_LENGTH];
    char answer[MAX_LENGTH];
} Question;

Question questions[MAX_QUESTIONS];

void generate_questions() {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_QUESTIONS; i++) {
        sprintf(questions[i].question, "What is the primary function of the following advanced technology?\n1. Quantum Entanglement");
        strcpy(questions[i].options[0], "A. Data transmission\nB. Energy production\nC. Brain-computer interface\nD. Time travel");
        strcpy(questions[i].answer, "A");

        sprintf(questions[i + 5].question, "Which of the following is a type of Artificial Intelligence used for complex problem solving?\n1. Reactive AI\n2. Procedural AI\n3. Rule-based AI\n4. Machine Learning AI");
        strcpy(questions[i + 5].options[0], "C. Rule-based AI\n");
        strcpy(questions[i + 5].options[1], "B. Procedural AI\n");
        strcpy(questions[i + 5].options[2], "A. Reactive AI\n");
        strcpy(questions[i + 5].options[3], "D. Machine Learning AI\n");
        strcpy(questions[i + 5].answer, "D");
    }
}

void print_question(int question_number) {
    printf("%s", questions[question_number].question);
    int i;
    for (i = 0; i < MAX_OPTIONS; i++) {
        printf("%s", questions[question_number].options[i]);
    }
}

int main() {
    int i, score = 0;
    generate_questions();

    for (i = 0; i < MAX_QUESTIONS; i++) {
        print_question(i);
        char user_answer[MAX_LENGTH];
        scanf("%s", user_answer);

        if (strcmp(user_answer, questions[i].answer) == 0) {
            printf("Correct! Your score is now %d.\n", ++score);
        } else {
            printf("Incorrect! The correct answer was %s.\n", questions[i].answer);
        }
    }

    printf("Your final score is %d.\n", score);

    return 0;
}