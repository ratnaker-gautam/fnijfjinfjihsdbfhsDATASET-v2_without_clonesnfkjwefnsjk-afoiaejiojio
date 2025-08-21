//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: unmistakable
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4
#define MAX_STUDENTS 50

struct question {
    char question[100];
    char correct_answer;
    char options[MAX_OPTIONS][100];
    int marks;
};

struct student {
    char name[50];
    int roll_no;
    int score;
};

void display_question(struct question q) {
    printf("\nQuestion %d:\n%s", q.marks, q.question);
    printf("\nOptions:\n");
    for(int i=0; i<q.marks-1; i++) {
        printf("Option %c: %s\n", 'A'+i, q.options[i]);
    }
}

void evaluate_answer(struct question q, char ans) {
    if(ans == q.correct_answer) {
        printf("\nCorrect Answer! Marks awarded: %d\n", q.marks);
    } else {
        printf("\nIncorrect Answer! Marks awarded: 0\n");
    }
}

void online_exam(struct question questions[], int num_questions) {
    struct student students[MAX_STUDENTS];
    int num_students = 0;

    printf("\nEnter number of students:\n");
    scanf("%d", &num_students);

    for(int i=0; i<num_students; i++) {
        printf("\nEnter name of student %d:\n", i+1);
        scanf("%s", students[i].name);
        printf("Enter roll number of student %d:\n", i+1);
        scanf("%d", &students[i].roll_no);
    }

    int score[MAX_STUDENTS] = {0};

    for(int i=0; i<num_questions; i++) {
        printf("\nQuestion %d:\n", questions[i].marks);
        display_question(questions[i]);
        char ans;
        scanf("%c", &ans);
        evaluate_answer(questions[i], ans);

        for(int j=0; j<num_students; j++) {
            if(ans == questions[i].correct_answer) {
                score[j] += questions[i].marks;
            }
        }
    }

    printf("\nScore Card:\n");
    for(int i=0; i<num_students; i++) {
        printf("\nStudent %s (Roll No. %d) scored %d marks\n", students[i].name, students[i].roll_no, score[i]);
    }
}

int main() {
    struct question questions[MAX_QUESTIONS];
    int num_questions = 0;

    printf("\nEnter number of questions:\n");
    scanf("%d", &num_questions);

    for(int i=0; i<num_questions; i++) {
        printf("\nEnter question %d:\n", i+1);
        scanf("%s", questions[i].question);
        printf("Enter correct answer for question %d:\n", i+1);
        scanf("%c", &questions[i].correct_answer);
        printf("Enter number of options for question %d:\n", i+1);
        scanf("%d", &questions[i].marks);

        for(int j=0; j<questions[i].marks-1; j++) {
            printf("Enter option %c for question %d:\n", 'A'+j, i+1);
            scanf("%s", questions[i].options[j]);
        }
    }

    online_exam(questions, num_questions);

    return 0;
}