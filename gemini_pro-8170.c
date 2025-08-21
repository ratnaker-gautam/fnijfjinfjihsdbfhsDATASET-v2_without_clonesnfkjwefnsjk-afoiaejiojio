//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 4

typedef struct {
    char question[256];
    char answers[MAX_ANSWERS][256];
    int correct_answer;
} Question;

Question questions[MAX_QUESTIONS];

int num_questions = 0;

void load_questions() {
    FILE *fp = fopen("questions.txt", "r");
    if (fp == NULL) {
        perror("Error opening questions file");
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (line[0] == '#') {
            continue;
        }

        Question question;
        sscanf(line, "%[^|]|%[^|]|%[^|]|%[^|]|%d", question.question, question.answers[0], question.answers[1], question.answers[2], question.answers[3], &question.correct_answer);

        questions[num_questions++] = question;
    }

    fclose(fp);
}

void take_test() {
    int score = 0;

    for (int i = 0; i < num_questions; i++) {
        printf("%s\n", questions[i].question);
        for (int j = 0; j < MAX_ANSWERS; j++) {
            printf("%d. %s\n", j + 1, questions[i].answers[j]);
        }

        int answer;
        scanf("%d", &answer);

        if (answer == questions[i].correct_answer) {
            score++;
        }
    }

    printf("Your score is %d out of %d\n", score, num_questions);
}

int main() {
    load_questions();
    take_test();

    return 0;
}