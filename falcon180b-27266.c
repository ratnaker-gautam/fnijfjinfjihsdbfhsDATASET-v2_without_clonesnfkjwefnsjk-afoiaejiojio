//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_ANSWERS 256

struct question {
    char question[MAX_QUESTIONS];
    char options[MAX_OPTIONS][MAX_ANSWERS];
    int answer;
};

void load_questions(struct question questions[]) {
    FILE *file;
    char line[MAX_QUESTIONS];
    int i, j;

    file = fopen("questions.txt", "r");

    if (file == NULL) {
        printf("Error loading questions.\n");
        exit(1);
    }

    for (i = 0; i < MAX_QUESTIONS; i++) {
        fgets(line, MAX_QUESTIONS, file);
        strcpy(questions[i].question, line);

        for (j = 0; j < MAX_OPTIONS; j++) {
            fgets(line, MAX_ANSWERS, file);
            strcpy(questions[i].options[j], line);
        }

        questions[i].answer = atoi(fgets(line, MAX_ANSWERS, file));
    }

    fclose(file);
}

int main() {
    struct question questions[MAX_QUESTIONS];
    int num_correct = 0;
    int i;

    load_questions(questions);

    for (i = 0; i < MAX_QUESTIONS; i++) {
        printf("Question %d: %s\n", i+1, questions[i].question);
        int j;
        for (j = 0; j < MAX_OPTIONS; j++) {
            printf("Option %d: %s\n", j+1, questions[i].options[j]);
        }

        int user_answer;
        scanf("%d", &user_answer);

        if (user_answer == questions[i].answer) {
            num_correct++;
        }
    }

    printf("You got %d out of %d questions correct.\n", num_correct, MAX_QUESTIONS);

    return 0;
}