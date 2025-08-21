//Falcon2-11B DATASET v1.0 Category: Online Examination System ; Style: imaginative
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/time.h>

struct exam {
    char *exam_name;
    int question_count;
    int max_marks;
    struct question *questions;
};

struct question {
    char *question;
    char *option1;
    char *option2;
    char *option3;
    char *option4;
    char *correct_option;
    int option_count;
};

void create_exam(struct exam *exam, char *exam_name, int question_count, int max_marks) {
    exam->exam_name = (char *)malloc(strlen(exam_name) + 1);
    strcpy(exam->exam_name, exam_name);
    exam->question_count = question_count;
    exam->max_marks = max_marks;
    exam->questions = (struct question *)malloc(question_count * sizeof(struct question));
    int i;
    for (i = 0; i < question_count; i++) {
        exam->questions[i].question = (char *)malloc(strlen(exam->exam_name) + 1);
        exam->questions[i].option1 = (char *)malloc(strlen(exam->exam_name) + 1);
        exam->questions[i].option2 = (char *)malloc(strlen(exam->exam_name) + 1);
        exam->questions[i].option3 = (char *)malloc(strlen(exam->exam_name) + 1);
        exam->questions[i].option4 = (char *)malloc(strlen(exam->exam_name) + 1);
        exam->questions[i].correct_option = (char *)malloc(strlen(exam->exam_name) + 1);
        exam->questions[i].option_count = 4;
        snprintf(exam->questions[i].question, strlen(exam->exam_name) + 1, "%s Question %d", exam->exam_name, i + 1);
        snprintf(exam->questions[i].option1, strlen(exam->exam_name) + 1, "%s Option 1", exam->exam_name);
        snprintf(exam->questions[i].option2, strlen(exam->exam_name) + 1, "%s Option 2", exam->exam_name);
        snprintf(exam->questions[i].option3, strlen(exam->exam_name) + 1, "%s Option 3", exam->exam_name);
        snprintf(exam->questions[i].option4, strlen(exam->exam_name) + 1, "%s Option 4", exam->exam_name);
        snprintf(exam->questions[i].correct_option, strlen(exam->exam_name) + 1, "%s Correct Option", exam->exam_name);
    }
}

int main() {
    struct exam exam;
    create_exam(&exam, "C Online Examination System", 5, 50);
    int choice, marks, i;
    printf("Welcome to C Online Examination System!\n");
    printf("1. Start Exam\n");
    printf("2. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    while (choice!= 2) {
        if (choice == 1) {
            printf("Exam started!\n");
            int correct_answers = 0;
            for (i = 0; i < exam.question_count; i++) {
                printf("%s\n", exam.questions[i].question);
                printf("%s\n", exam.questions[i].option1);
                printf("%s\n", exam.questions[i].option2);
                printf("%s\n", exam.questions[i].option3);
                printf("%s\n", exam.questions[i].option4);
                printf("Enter your answer: ");
                scanf("%d", &marks);
                if (marks == exam.questions[i].option_count) {
                    correct_answers++;
                }
            }
            if (correct_answers == exam.question_count) {
                printf("Congratulations! You have completed the exam with 100% accuracy.\n");
            } else {
                printf("Sorry! You have not completed the exam with 100% accuracy.\n");
            }
            printf("Do you want to start the exam again? (y/n): ");
            scanf("%c", &choice);
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}