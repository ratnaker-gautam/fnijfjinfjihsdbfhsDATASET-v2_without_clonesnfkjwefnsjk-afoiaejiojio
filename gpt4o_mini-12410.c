//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_STUDENTS 100
#define MAX_OPTION 4

typedef struct {
    char question[256];
    char options[MAX_OPTION][256];
    int correctAnswer;
} Question;

typedef struct {
    char name[50];
    char rollNumber[15];
    int score;
} Student;

typedef struct {
    Question questions[MAX_QUESTIONS];
    int questionCount;
} Exam;

Exam exam;
Student students[MAX_STUDENTS];
int studentCount = 0;

void addQuestion() {
    if (exam.questionCount >= MAX_QUESTIONS) {
        printf("Maximum question limit reached!\n");
        return;
    }

    Question *q = &exam.questions[exam.questionCount];

    printf("Enter question: ");
    getchar(); // Consume leftover newline
    fgets(q->question, sizeof(q->question), stdin);
    q->question[strcspn(q->question, "\n")] = 0; // Remove newline

    for (int i = 0; i < MAX_OPTION; i++) {
        printf("Enter option %d: ", i + 1);
        fgets(q->options[i], sizeof(q->options[i]), stdin);
        q->options[i][strcspn(q->options[i], "\n")] = 0; // Remove newline
    }

    printf("Enter correct answer (1-%d): ", MAX_OPTION);
    scanf("%d", &q->correctAnswer);
    exam.questionCount++;
    printf("Question added successfully!\n");
}

void takeExam() {
    if (exam.questionCount == 0) {
        printf("No questions available for the exam.\n");
        return;
    }

    Student student;
    printf("Enter your name: ");
    getchar(); // Consume leftover newline
    fgets(student.name, sizeof(student.name), stdin);
    student.name[strcspn(student.name, "\n")] = 0; // Remove newline

    printf("Enter your roll number: ");
    fgets(student.rollNumber, sizeof(student.rollNumber), stdin);
    student.rollNumber[strcspn(student.rollNumber, "\n")] = 0; // Remove newline

    student.score = 0;

    for (int i = 0; i < exam.questionCount; i++) {
        printf("\nQuestion %d: %s\n", i + 1, exam.questions[i].question);
        for (int j = 0; j < MAX_OPTION; j++) {
            printf("%d. %s\n", j + 1, exam.questions[i].options[j]);
        }

        int answer;
        printf("Your answer (1-%d): ", MAX_OPTION);
        scanf("%d", &answer);

        if (answer == exam.questions[i].correctAnswer) {
            printf("Correct!\n");
            student.score++;
        } else {
            printf("Wrong! Correct answer was %d. %s\n", exam.questions[i].correctAnswer, exam.questions[i].options[exam.questions[i].correctAnswer - 1]);
        }
    }

    students[studentCount++] = student;
    printf("\nExam finished! Your score: %d/%d\n", student.score, exam.questionCount);
}

void viewResults() {
    if (studentCount == 0) {
        printf("No results available to display.\n");
        return;
    }

    printf("\nList of students and their scores:\n");
    for (int i = 0; i < studentCount; i++) {
        printf("Name: %s, Roll Number: %s, Score: %d/%d\n", students[i].name, students[i].rollNumber, students[i].score, exam.questionCount);
    }
}

void menu() {
    int choice;
    do {
        printf("\nOnline Examination System\n");
        printf("1. Add Question\n");
        printf("2. Take Exam\n");
        printf("3. View Results\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addQuestion();
                break;
            case 2:
                takeExam();
                break;
            case 3:
                viewResults();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);
}

int main() {
    exam.questionCount = 0;
    menu();
    return 0;
}