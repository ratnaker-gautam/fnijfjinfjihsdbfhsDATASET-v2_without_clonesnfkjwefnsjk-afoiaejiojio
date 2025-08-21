//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_ANSWERS 10
#define MAX_STUDENTS 50
#define MAX_STUDENT_NAME_LENGTH 50

typedef struct {
    char name[MAX_STUDENT_NAME_LENGTH];
    int score;
} Student;

typedef struct {
    char question[MAX_STUDENT_NAME_LENGTH];
    int num_options;
    char options[MAX_QUESTIONS][MAX_OPTIONS][MAX_STUDENT_NAME_LENGTH];
    char answer[MAX_STUDENT_NAME_LENGTH];
} Question;

int main() {
    srand(time(NULL));
    int num_questions;
    printf("Enter the number of questions: ");
    scanf("%d", &num_questions);
    Question questions[num_questions];
    for (int i = 0; i < num_questions; ++i) {
        printf("Enter question %d: ", i+1);
        scanf("%s", questions[i].question);
        printf("Enter the number of options: ");
        scanf("%d", &questions[i].num_options);
        for (int j = 0; j < questions[i].num_options; ++j) {
            printf("Enter option %d: ", j+1);
            scanf("%s", questions[i].options[j]);
        }
        strcpy(questions[i].answer, questions[i].options[rand() % questions[i].num_options]);
    }
    int num_students;
    printf("Enter the number of students: ");
    scanf("%d", &num_students);
    Student students[num_students];
    for (int i = 0; i < num_students; ++i) {
        printf("Enter student name: ");
        scanf("%s", students[i].name);
        students[i].score = 0;
    }
    for (int i = 0; i < num_questions; ++i) {
        for (int j = 0; j < num_students; ++j) {
            printf("Student %s, question %d: %s\n", students[j].name, i+1, questions[i].question);
            printf("  %s\n", questions[i].options[0]);
            for (int k = 1; k < questions[i].num_options; ++k) {
                printf("  %s\n", questions[i].options[k]);
            }
            char answer[MAX_STUDENT_NAME_LENGTH];
            scanf("%s", answer);
            if (strcmp(answer, questions[i].answer) == 0) {
                students[j].score++;
            }
        }
    }
    printf("Results:\n");
    for (int i = 0; i < num_students; ++i) {
        printf("Student %s scored %d out of %d\n", students[i].name, students[i].score, num_questions);
    }
    return 0;
}