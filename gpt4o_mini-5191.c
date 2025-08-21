//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_OPTIONS 4

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][100];
    char answer;
} Question;

void initializeQuestions(Question questions[]) {
    // Example questions
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "A. Berlin");
    strcpy(questions[0].options[1], "B. Madrid");
    strcpy(questions[0].options[2], "C. Paris");
    strcpy(questions[0].options[3], "D. Lisbon");
    questions[0].answer = 'C';

    strcpy(questions[1].question, "Which planet is known as the Red Planet?");
    strcpy(questions[1].options[0], "A. Earth");
    strcpy(questions[1].options[1], "B. Mars");
    strcpy(questions[1].options[2], "C. Jupiter");
    strcpy(questions[1].options[3], "D. Saturn");
    questions[1].answer = 'B';

    strcpy(questions[2].question, "Which language is used for web development?");
    strcpy(questions[2].options[0], "A. HTML");
    strcpy(questions[2].options[1], "B. Python");
    strcpy(questions[2].options[2], "C. C++");
    strcpy(questions[2].options[3], "D. Java");
    questions[2].answer = 'A';

    strcpy(questions[3].question, "What is the largest mammal in the world?");
    strcpy(questions[3].options[0], "A. Elephant");
    strcpy(questions[3].options[1], "B. Blue Whale");
    strcpy(questions[3].options[2], "C. Giraffe");
    strcpy(questions[3].options[3], "D. Great White Shark");
    questions[3].answer = 'B';

    strcpy(questions[4].question, "Which country is known for sushi?");
    strcpy(questions[4].options[0], "A. China");
    strcpy(questions[4].options[1], "B. Japan");
    strcpy(questions[4].options[2], "C. Thailand");
    strcpy(questions[4].options[3], "D. Korea");
    questions[4].answer = 'B';
}

void conductExam(Question questions[], int *score) {
    char userAnswer;
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("\nQuestion %d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%s\n", questions[i].options[j]);
        }
        printf("Your answer (A/B/C/D): ");
        scanf(" %c", &userAnswer);

        if (userAnswer == questions[i].answer) {
            (*score)++;
        } else {
            printf("Wrong! The correct answer is %c.\n", questions[i].answer);
        }
    }
}

void displayScore(int score) {
    printf("\nYour total score is: %d out of %d\n", score, MAX_QUESTIONS);
}

int main() {
    Question questions[MAX_QUESTIONS];
    int score = 0;

    printf("Welcome to the Online Examination System\n");
    printf("=========================================\n");

    initializeQuestions(questions);
    conductExam(questions, &score);
    displayScore(score);

    return 0;
}