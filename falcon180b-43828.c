//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 4
#define MAX_OPTIONS 10
#define MAX_STUDENTS 50
#define PASS_PERCENTAGE 60

typedef struct {
    char question[100];
    char correct_answer;
    char options[MAX_OPTIONS][50];
    int num_options;
} Question;

typedef struct {
    char name[50];
    int roll_no;
    int score;
} Student;

void generate_question(Question *q) {
    int i;
    char ch;
    printf("Enter question: ");
    scanf("%s", q->question);
    printf("Enter correct answer (A/B/C/D): ");
    scanf(" %c", &ch);
    q->correct_answer = ch;
    printf("Enter number of options: ");
    scanf("%d", &q->num_options);
    for (i = 0; i < q->num_options; i++) {
        printf("Enter option %d: ", i + 1);
        scanf("%s", q->options[i]);
    }
}

int evaluate_answer(char correct_answer, char student_answer) {
    if (correct_answer == student_answer) {
        return 1;
    } else {
        return 0;
    }
}

void display_question(Question q) {
    int i;
    printf("%s\n", q.question);
    for (i = 0; i < q.num_options; i++) {
        printf("%c. %s\n", 'A' + i, q.options[i]);
    }
}

void take_exam(Student *students, Question *questions, int num_questions) {
    int i, j, correct_answers = 0;
    char answer;
    for (i = 0; i < num_questions; i++) {
        display_question(questions[i]);
        printf("Enter your answer (A/B/C/D): ");
        scanf(" %c", &answer);
        if (evaluate_answer(questions[i].correct_answer, answer)) {
            correct_answers++;
        }
    }
    printf("\nYou got %d out of %d questions correct.\n", correct_answers, num_questions);
}

int main() {
    srand(time(NULL));
    Question questions[MAX_QUESTIONS];
    Student students[MAX_STUDENTS];
    int num_questions, num_students;
    printf("Enter number of questions: ");
    scanf("%d", &num_questions);
    printf("Enter number of students: ");
    scanf("%d", &num_students);
    for (int i = 0; i < num_questions; i++) {
        generate_question(&questions[i]);
    }
    for (int i = 0; i < num_students; i++) {
        printf("Enter name of student %d: ", i + 1);
        scanf("%s", students[i].name);
        printf("Enter roll number of student %d: ", i + 1);
        scanf("%d", &students[i].roll_no);
    }
    for (int i = 0; i < num_students; i++) {
        take_exam(&students[i], questions, num_questions);
    }
    return 0;
}