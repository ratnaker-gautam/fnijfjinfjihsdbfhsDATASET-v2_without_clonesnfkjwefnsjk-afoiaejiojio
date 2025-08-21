//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 4
#define MAX_STUDENTS 50

typedef struct {
    char name[50];
    int score;
} Student;

typedef struct {
    char question[100];
    char options[MAX_ANSWERS][100];
    int answer;
} Question;

Question questions[MAX_QUESTIONS];
Student students[MAX_STUDENTS];
int num_questions, num_students;

void read_questions(void) {
    FILE *fp;
    char line[100];
    int i = 0;

    fp = fopen("questions.txt", "r");
    if (fp == NULL) {
        printf("Error opening questions file.\n");
        exit(1);
    }

    while (fgets(line, 100, fp)!= NULL) {
        strcpy(questions[i].question, line);
        i++;
    }

    fclose(fp);
    num_questions = i;
}

void read_students(void) {
    FILE *fp;
    char line[100];
    int i = 0;

    fp = fopen("students.txt", "r");
    if (fp == NULL) {
        printf("Error opening students file.\n");
        exit(1);
    }

    while (fgets(line, 100, fp)!= NULL) {
        strcpy(students[i].name, line);
        i++;
    }

    fclose(fp);
    num_students = i;
}

void generate_options(Question *q) {
    int j;

    for (j = 0; j < MAX_ANSWERS; j++) {
        sprintf(q->options[j], "Option %d", j+1);
    }
}

void shuffle_options(Question *q) {
    int i, j, temp;

    for (i = 0; i < MAX_ANSWERS; i++) {
        for (j = i+1; j < MAX_ANSWERS; j++) {
            if (rand() % 2 == 0) {
                temp = q->options[i];
                strcpy(q->options[i], q->options[j]);
                strcpy(q->options[j], temp);
            }
        }
    }
}

int main() {
    int i, j, k, score = 0;

    read_questions();
    read_students();

    printf("Welcome to the Cyberpunk Online Examination System!\n");

    for (i = 0; i < num_questions; i++) {
        printf("\nQuestion %d: %s", i+1, questions[i].question);
        generate_options(&questions[i]);
        shuffle_options(&questions[i]);

        for (j = 0; j < MAX_ANSWERS; j++) {
            printf("\n%s", questions[i].options[j]);
        }

        printf("\nEnter your answer (1-%d): ", MAX_ANSWERS);
        scanf("%d", &k);

        if (k == questions[i].answer) {
            score++;
            printf("\nCorrect!\n");
        } else {
            printf("\nIncorrect.\n");
        }
    }

    printf("\nYour final score is: %d out of %d\n", score, num_questions);

    return 0;
}