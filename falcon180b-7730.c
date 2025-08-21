//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_STUDENTS 50
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Student;

typedef struct {
    char question[100];
    char options[MAX_OPTIONS][50];
    char answer;
} Question;

Question questions[MAX_QUESTIONS];
int num_questions;

void read_questions(FILE *file) {
    char line[100];
    int i = 0;
    while (fgets(line, sizeof(line), file)) {
        if (i >= MAX_QUESTIONS) {
            printf("Error: Too many questions.\n");
            exit(1);
        }
        strcpy(questions[i].question, line);
        questions[i].answer = 'A';
        int j = 0;
        while (fgets(line, sizeof(line), file)) {
            if (j >= MAX_OPTIONS) {
                printf("Error: Too many options.\n");
                exit(1);
            }
            strcpy(questions[i].options[j], line);
            j++;
        }
        i++;
    }
    num_questions = i;
}

int main() {
    FILE *file;
    file = fopen("questions.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open questions file.\n");
        exit(1);
    }
    read_questions(file);
    fclose(file);

    int num_students;
    printf("Enter the number of students: ");
    scanf("%d", &num_students);

    Student students[MAX_STUDENTS];
    for (int i = 0; i < num_students; i++) {
        printf("Enter student name: ");
        scanf("%s", students[i].name);
        students[i].score = 0;
    }

    int num_correct_answers = 0;
    for (int i = 0; i < num_questions; i++) {
        printf("Question %d: %s\n", i+1, questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("Option %c: %s\n", 'A' + j, questions[i].options[j]);
        }
        printf("Enter your answer: ");
        char answer;
        scanf(" %c", &answer);
        if (answer == questions[i].answer) {
            num_correct_answers++;
        }
    }

    printf("Your score is %d/%d\n", num_correct_answers, num_questions);

    return 0;
}