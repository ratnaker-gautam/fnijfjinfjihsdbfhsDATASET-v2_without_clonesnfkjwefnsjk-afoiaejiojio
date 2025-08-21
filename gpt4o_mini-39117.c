//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5

typedef struct {
    char question[256];
    char options[4][100];
    char answer;
} Question;

void initializeQuestions(Question *questions) {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "A) Berlin");
    strcpy(questions[0].options[1], "B) Madrid");
    strcpy(questions[0].options[2], "C) Paris");
    strcpy(questions[0].options[3], "D) Lisbon");
    questions[0].answer = 'C';

    strcpy(questions[1].question, "Which planet is known as the Red Planet?");
    strcpy(questions[1].options[0], "A) Earth");
    strcpy(questions[1].options[1], "B) Mars");
    strcpy(questions[1].options[2], "C) Jupiter");
    strcpy(questions[1].options[3], "D) Saturn");
    questions[1].answer = 'B';

    strcpy(questions[2].question, "What is the largest ocean on Earth?");
    strcpy(questions[2].options[0], "A) Atlantic Ocean");
    strcpy(questions[2].options[1], "B) Indian Ocean");
    strcpy(questions[2].options[2], "C) Arctic Ocean");
    strcpy(questions[2].options[3], "D) Pacific Ocean");
    questions[2].answer = 'D';

    strcpy(questions[3].question, "What is the smallest prime number?");
    strcpy(questions[3].options[0], "A) 0");
    strcpy(questions[3].options[1], "B) 1");
    strcpy(questions[3].options[2], "C) 2");
    strcpy(questions[3].options[3], "D) 3");
    questions[3].answer = 'C';

    strcpy(questions[4].question, "What is the chemical symbol for water?");
    strcpy(questions[4].options[0], "A) O2");
    strcpy(questions[4].options[1], "B) H2O");
    strcpy(questions[4].options[2], "C) CO2");
    strcpy(questions[4].options[3], "D) H2");
    questions[4].answer = 'B';
}

void conductExam(Question *questions) {
    char userAnswer;
    int score = 0;

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("\nQuestion %d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%s\n", questions[i].options[j]);
        }

        printf("Your answer (A/B/C/D): ");
        scanf(" %c", &userAnswer);

        if (userAnswer == questions[i].answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer is %c\n", questions[i].answer);
        }
    }

    printf("\nYou scored %d out of %d.\n", score, MAX_QUESTIONS);
}

int main() {
    Question questions[MAX_QUESTIONS];

    printf("Welcome to the Online Examination System!\n");
    initializeQuestions(questions);
    conductExam(questions);

    printf("Thank you for participating!\n");
    return 0;
}