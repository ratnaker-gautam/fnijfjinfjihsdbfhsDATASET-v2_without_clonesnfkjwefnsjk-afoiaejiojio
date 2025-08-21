//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 4
#define MAX_STUDENTS 100
#define MAX_NAME_LEN 50
#define MAX_ANSWER_LEN 100
#define PASSING_GRADE 60

typedef struct {
    char name[MAX_NAME_LEN];
    int score;
} Student;

typedef struct {
    char question[MAX_ANSWER_LEN];
    char answer[MAX_ANSWER_LEN];
    int correct_answer;
} Question;

void generate_question(Question *question) {
    int random_answer = rand() % MAX_ANSWERS;
    strcpy(question->answer, "A");
    question->correct_answer = random_answer;
    for (int i = 1; i < MAX_ANSWERS; i++) {
        strcat(question->answer, ",B");
        if (i == random_answer) {
            strcat(question->answer, ",C");
        }
    }
    strcat(question->answer, ",D");
}

int main() {
    srand(time(NULL));

    Question questions[MAX_QUESTIONS];
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        strcpy(questions[i].question, "What is the capital of France? ");
        generate_question(&questions[i]);
    }

    int num_students;
    printf("Enter the number of students: ");
    scanf("%d", &num_students);

    Student students[MAX_STUDENTS];
    for (int i = 0; i < num_students; i++) {
        printf("Enter student %d's name: ", i + 1);
        scanf("%s", students[i].name);
    }

    int num_correct_answers = 0;
    for (int i = 0; i < num_students; i++) {
        for (int j = 0; j < MAX_QUESTIONS; j++) {
            int answer_index;
            printf("Student %s, answer question %d: ", students[i].name, j + 1);
            scanf("%d", &answer_index);
            if (answer_index == questions[j].correct_answer) {
                num_correct_answers++;
            }
        }
        printf("\n");
    }

    int passing_students = 0;
    for (int i = 0; i < num_students; i++) {
        if (students[i].score >= PASSING_GRADE) {
            passing_students++;
        }
    }

    printf("Number of students who passed: %d\n", passing_students);

    return 0;
}