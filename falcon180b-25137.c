//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 4
#define MAX_STUDENTS 100

typedef struct {
    char name[50];
    int student_id;
} Student;

typedef struct {
    char question[100];
    char answers[MAX_ANSWERS][50];
    int correct_answer;
} Question;

typedef struct {
    int num_questions;
    int num_students;
    int max_score;
    Question questions[MAX_QUESTIONS];
    Student students[MAX_STUDENTS];
} Exam;

void generate_exam(Exam *exam) {
    srand(time(NULL));
    int i, j;
    for (i = 0; i < exam->num_questions; i++) {
        exam->questions[i].correct_answer = rand() % MAX_ANSWERS;
        for (j = 0; j < MAX_ANSWERS; j++) {
            sprintf(exam->questions[i].answers[j], "Answer %d", j + 1);
        }
    }
    for (i = 0; i < exam->num_students; i++) {
        sprintf(exam->students[i].name, "Student %d", i + 1);
        exam->students[i].student_id = i + 1;
    }
}

int main() {
    Exam exam;
    exam.num_questions = 10;
    exam.num_students = 5;
    exam.max_score = 100;
    generate_exam(&exam);

    int i, j, k;
    for (i = 0; i < exam.num_students; i++) {
        printf("Student %d, please enter your answers:\n", i + 1);
        for (j = 0; j < exam.num_questions; j++) {
            printf("Question %d: %s\n", j + 1, exam.questions[j].question);
            for (k = 0; k < MAX_ANSWERS; k++) {
                printf("%d. %s\n", k + 1, exam.questions[j].answers[k]);
            }
            int answer;
            scanf("%d", &answer);
            if (answer == exam.questions[j].correct_answer) {
                printf("Correct!\n");
            } else {
                printf("Incorrect.\n");
            }
        }
        printf("Your score is %d out of %d.\n", i * exam.max_score / exam.num_questions, exam.max_score);
    }

    return 0;
}