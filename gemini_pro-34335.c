//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char name[50];
    int roll_no;
    int marks[5];
    float average;
};

struct Question {
    char question[100];
    char options[4][50];
    int correct_answer;
};

struct Exam {
    char name[50];
    int duration;
    int num_questions;
    struct Question questions[10];
};

void print_student(struct Student student) {
    printf("Name: %s\n", student.name);
    printf("Roll No: %d\n", student.roll_no);
    printf("Marks: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", student.marks[i]);
    }
    printf("\n");
    printf("Average: %.2f\n", student.average);
}

void print_question(struct Question question) {
    printf("%s\n", question.question);
    for (int i = 0; i < 4; i++) {
        printf("%d. %s\n", i + 1, question.options[i]);
    }
}

void print_exam(struct Exam exam) {
    printf("Name: %s\n", exam.name);
    printf("Duration: %d minutes\n", exam.duration);
    printf("Number of Questions: %d\n", exam.num_questions);
    for (int i = 0; i < exam.num_questions; i++) {
        printf("Question %d:\n", i + 1);
        print_question(exam.questions[i]);
    }
}

int main() {
    // Create a student
    struct Student student = {
        .name = "John Doe",
        .roll_no = 12345,
        .marks = {85, 90, 75, 80, 95},
        .average = 85.0
    };

    // Print the student details
    print_student(student);

    // Create a question
    struct Question question = {
        .question = "What is the capital of India?",
        .options = {
            "Mumbai",
            "Delhi",
            "Bangalore",
            "Chennai"
        },
        .correct_answer = 2
    };

    // Print the question
    print_question(question);

    // Create an exam
    struct Exam exam = {
        .name = "Online Examination",
        .duration = 60,
        .num_questions = 10,
        .questions = {
            // Add questions here
        }
    };

    // Print the exam details
    print_exam(exam);

    return 0;
}