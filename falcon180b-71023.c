//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_QUESTIONS 10
#define NUM_ANSWERS 4
#define CORRECT_ANSWER 3

typedef struct {
    char question[100];
    char answer1[100];
    char answer2[100];
    char answer3[100];
    char answer4[100];
    int correctAnswer;
} Question;

void generateQuestion(Question* q) {
    srand(time(NULL));
    int correctIndex = rand() % NUM_ANSWERS;
    q->correctAnswer = correctIndex + 1;
    printf("Question %d: %s\n", q->correctAnswer, q->question);
    for (int i = 0; i < NUM_ANSWERS; i++) {
        if (i == correctIndex) {
            printf("%d. %s\n", i+1, q->answer1);
        } else {
            printf("%d. %s\n", i+1, q->answer2);
        }
    }
}

int main() {
    Question questions[NUM_QUESTIONS];
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        strcpy(questions[i].question, "What is the capital of France? ");
        strcpy(questions[i].answer1, "Paris");
        strcpy(questions[i].answer2, "London");
        strcpy(questions[i].answer3, "Berlin");
        strcpy(questions[i].answer4, "Madrid");
    }

    int score = 0;
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        generateQuestion(&questions[i]);
        int answer;
        scanf("%d", &answer);
        if (answer == questions[i].correctAnswer) {
            score++;
        }
    }

    printf("Your score is %d out of %d\n", score, NUM_QUESTIONS);

    return 0;
}