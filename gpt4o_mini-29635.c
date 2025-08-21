//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_QUESTIONS 10

typedef struct {
    char question[256];
    char options[4][50];
    int answer; // index of the correct answer
} Question;

typedef struct {
    char name[100];
    char email[100];
    int score;
} Student;

Student students[MAX_STUDENTS];
int student_count = 0;
Question questions[MAX_QUESTIONS];
int question_count = 0;

void add_question(char *question_text, char options[4][50], int answer) {
    strcpy(questions[question_count].question, question_text);
    for (int i = 0; i < 4; i++) {
        strcpy(questions[question_count].options[i], options[i]);
    }
    questions[question_count].answer = answer;
    question_count++;
}

void register_student() {
    if (student_count >= MAX_STUDENTS) {
        printf("Cannot register more students.\n");
        return;
    }
    printf("Enter your name: ");
    scanf("%s", students[student_count].name);
    printf("Enter your email: ");
    scanf("%s", students[student_count].email);
    students[student_count].score = 0;
    student_count++;
    printf("Registration successful!\n");
}

void take_exam(int student_index) {
    printf("Starting the exam...\n");
    for (int i = 0; i < question_count; i++) {
        printf("%s\n", questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%d. %s\n", j + 1, questions[i].options[j]);
        }
        int answer;
        printf("Your answer (1-4): ");
        scanf("%d", &answer);
        if (answer - 1 == questions[i].answer) {
            students[student_index].score++;
        }
    }
    printf("Exam completed! Your score: %d out of %d\n", students[student_index].score, question_count);
}

void view_scores() {
    printf("Scores of registered students:\n");
    for (int i = 0; i < student_count; i++) {
        printf("Name: %s, Email: %s, Score: %d\n", students[i].name, students[i].email, students[i].score);
    }
}

int main() {
    // Adding questions
    char options1[4][50] = {"Paris", "London", "Berlin", "Madrid"};
    add_question("What is the capital of France?", options1, 0);
    
    char options2[4][50] = {"5", "6", "7", "8"};
    add_question("What is 2 + 2 multiplied by 2?", options2, 1);
    
    char options3[4][50] = {"Mercury", "Venus", "Earth", "Mars"};
    add_question("Which is the closest planet to the Sun?", options3, 0);
    
    int choice;
    while (1) {
        printf("\nOnline Examination System\n");
        printf("1. Register\n");
        printf("2. Take Exam\n");
        printf("3. View Scores\n");
        printf("4. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                register_student();
                break;
            case 2: {
                int student_index;
                printf("Enter your student index (0 to %d): ", student_count - 1);
                scanf("%d", &student_index);
                if (student_index >= 0 && student_index < student_count) {
                    take_exam(student_index);
                } else {
                    printf("Invalid student index.\n");
                }
                break;
            }
            case 3:
                view_scores();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}