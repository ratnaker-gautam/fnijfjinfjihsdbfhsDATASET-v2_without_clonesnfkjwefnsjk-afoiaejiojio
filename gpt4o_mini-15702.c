//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_STUDENTS 100
#define MAX_QUESTIONS 10

typedef struct {
    char question[256];
    char options[4][100];
    int answer;
} Question;

typedef struct {
    char name[50];
    int score;
} Student;

typedef struct {
    Question questions[MAX_QUESTIONS];
    int totalQuestions;
} Exam;

void initializeExam(Exam *exam) {
    exam->totalQuestions = 2; // Just for demo, can be extended
    strcpy(exam->questions[0].question, "What is the neon sign style identified with a self-aware society?");
    strcpy(exam->questions[0].options[0], "A) Synthwave");
    strcpy(exam->questions[0].options[1], "B) Outrun");
    strcpy(exam->questions[0].options[2], "C) Cyberpunk");
    strcpy(exam->questions[0].options[3], "D) Dystopian");
    exam->questions[0].answer = 2;

    strcpy(exam->questions[1].question, "Which tech is portrayed to control society by corporations?");
    strcpy(exam->questions[1].options[0], "A) Augmented Reality");
    strcpy(exam->questions[1].options[1], "B) Neuralink");
    strcpy(exam->questions[1].options[2], "C) AI Overlords");
    strcpy(exam->questions[1].options[3], "D) Drones");
    exam->questions[1].answer = 2;
}

void displayQuestion(Question question) {
    printf("%s\n", question.question);
    for (int i = 0; i < 4; i++) {
        printf("%s\n", question.options[i]);
    }
}

void takeExam(Student *student, Exam *exam) {
    printf("Welcome to the Neon District Exam, %s!\n", student->name);
    student->score = 0;
    for (int i = 0; i < exam->totalQuestions; i++) {
        displayQuestion(exam->questions[i]);
        int response;
        printf("Your answer (1-4): ");
        scanf("%d", &response);
        if (response - 1 == exam->questions[i].answer) {
            printf("Correct!\n\n");
            student->score++;
        } else {
            printf("Incorrect! The right answer is: %s\n\n", exam->questions[i].options[exam->questions[i].answer]);
        }
    }
    printf("Your total score is: %d/%d\n", student->score, exam->totalQuestions);
}

void displayLeaderboard(Student students[], int count) {
    printf("[LEADERBOARD] - Cyber City Nexus\n");
    for (int i = 0; i < count; i++) {
        printf("%s - Score: %d\n", students[i].name, students[i].score);
    }
}

int main() {
    Exam exam;
    initializeExam(&exam);

    Student students[MAX_STUDENTS];
    int registeredStudents = 0;
    int choice;

    do {
        printf("|| Cyberpunk Examination System ||\n");
        printf("1. Register\n2. Take Exam\n3. Display Leaderboard\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To clear the newline character after entering choice

        switch (choice) {
            case 1: {
                if (registeredStudents < MAX_STUDENTS) {
                    printf("Enter your name: ");
                    fgets(students[registeredStudents].name, 50, stdin);
                    students[registeredStudents].name[strcspn(students[registeredStudents].name, "\n")] = '\0'; // Remove newline
                    students[registeredStudents].score = 0;
                    registeredStudents++;
                    printf("Registration successful for %s!\n", students[registeredStudents - 1].name);
                } else {
                    printf("Registration Failed! Maximum students reached.\n");
                }
                break;
            }
            case 2: {
                printf("Enter your name (exactly as registered): ");
                char name[50];
                fgets(name, 50, stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove newline

                int found = 0;
                for (int i = 0; i < registeredStudents; i++) {
                    if (strcmp(students[i].name, name) == 0) {
                        takeExam(&students[i], &exam);
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("Registration not found!\n");
                }
                break;
            }
            case 3:
                displayLeaderboard(students, registeredStudents);
                break;
            case 4:
                printf("Exiting Cyber City Nexus. Stay neon!\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
                break;
        }
        printf("\n");

    } while (choice != 4);

    return 0;
}