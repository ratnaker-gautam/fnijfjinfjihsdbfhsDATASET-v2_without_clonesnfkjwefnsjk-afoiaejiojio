//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_STUDENTS 100

typedef struct {
    char question[100];
    char options[MAX_OPTIONS][100];
    char answer;
} Question;

typedef struct {
    char name[50];
    int score;
} Student;

void generateRandomQuestions(Question questions[]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        sprintf(questions[i].question, "Question %d", i+1);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            sprintf(questions[i].options[j], "Option %d", j+1);
        }
        questions[i].answer = rand() % 4 + 1; // 1-4 options, 1-based indexing
    }
}

void takeExam(Student students[], Question questions[]) {
    int numStudents = 0;
    while (numStudents < MAX_STUDENTS) {
        printf("Enter name of student (or 'q' to quit): ");
        scanf("%s", students[numStudents].name);
        if (strcmp(students[numStudents].name, "q") == 0) {
            break;
        }
        numStudents++;
    }

    printf("Exam starting for %d students...\n", numStudents);
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("Question %d: %s\n", i+1, questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j+1, questions[i].options[j]);
        }
        printf("Enter answer (1-%d): ", MAX_OPTIONS);
        scanf("%d", &students[0].score);
    }

    printf("Exam finished.\n");
}

int main() {
    Question questions[MAX_QUESTIONS];
    generateRandomQuestions(questions);

    Student students[MAX_STUDENTS];
    takeExam(students, questions);

    return 0;
}