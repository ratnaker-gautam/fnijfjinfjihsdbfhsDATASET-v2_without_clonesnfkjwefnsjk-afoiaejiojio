//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_ANSWERS 26
#define MAX_STUDENTS 100

struct question {
    char question[100];
    char options[MAX_OPTIONS][100];
    char answer;
};

struct student {
    char name[50];
    int score;
};

void read_questions(struct question questions[]) {
    FILE *fp;
    char line[200];
    int i, j;

    fp = fopen("questions.txt", "r");
    if (fp == NULL) {
        printf("Error: Cannot open questions file.\n");
        exit(1);
    }

    i = 0;
    while (fgets(line, sizeof(line), fp)!= NULL) {
        j = 0;
        strcpy(questions[i].question, line);
        while (fgets(line, sizeof(line), fp)!= NULL && j < MAX_OPTIONS) {
            strcpy(questions[i].options[j], line);
            j++;
        }
        questions[i].answer = line[0];
        i++;
    }

    fclose(fp);
}

void read_students(struct student students[]) {
    FILE *fp;
    char line[50];
    int i;

    fp = fopen("students.txt", "r");
    if (fp == NULL) {
        printf("Error: Cannot open students file.\n");
        exit(1);
    }

    i = 0;
    while (fscanf(fp, "%s", line)!= EOF) {
        strcpy(students[i].name, line);
        i++;
    }

    fclose(fp);
}

void take_exam(struct question questions[], struct student students[]) {
    int i, j, k, correct_answers = 0;

    for (i = 0; i < MAX_QUESTIONS; i++) {
        printf("\nQuestion %d:\n%s\n", i+1, questions[i].question);
        for (j = 0; j < MAX_OPTIONS; j++) {
            printf("%c. %s\n", 'A' + j, questions[i].options[j]);
        }
        scanf("%c", &students[0].score);
        k = 0;
        while (questions[i].options[k][0]!= '\0' && questions[i].options[k][0]!= students[0].score) {
            k++;
        }
        if (questions[i].options[k][0] == students[0].score) {
            correct_answers++;
        }
    }

    printf("\nYour score is %d out of %d.\n", correct_answers, MAX_QUESTIONS);
}

int main() {
    struct question questions[MAX_QUESTIONS];
    struct student students[MAX_STUDENTS];

    read_questions(questions);
    read_students(students);

    take_exam(questions, students);

    return 0;
}