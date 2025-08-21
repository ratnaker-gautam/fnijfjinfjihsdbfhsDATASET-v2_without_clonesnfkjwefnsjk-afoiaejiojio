//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_QUESTIONS 10
#define MAX_OPTION_LENGTH 100

typedef struct {
    char question[256];
    char options[4][MAX_OPTION_LENGTH];
    int answer_index; // correct answer index (0-3)
} Question;

typedef struct {
    char username[50];
    char password[50];
} Student;

Student students[MAX_STUDENTS];
int student_count = 0;

Question questions[MAX_QUESTIONS];
int question_count = 0;

// Function declarations
void register_student();
void login();
void load_questions();
void take_exam();
void display_results(int score);

int main() {
    int choice;
    load_questions();

    while (1) {
        printf("\n=== Online Examination System ===\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                register_student();
                break;
            case 2:
                login();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void register_student() {
    if (student_count >= MAX_STUDENTS) {
        printf("Registration limit reached!\n");
        return;
    }

    printf("\nRegister a new student\n");
    printf("Enter username: ");
    scanf("%s", students[student_count].username);
    printf("Enter password: ");
    scanf("%s", students[student_count].password);
    student_count++;
    printf("Registration successful!\n");
}

void login() {
    char username[50], password[50];
    printf("\nLogin\n");
    printf("Enter username: ");
    scanf("%s", username);
    printf("Enter password: ");
    scanf("%s", password);

    for (int i = 0; i < student_count; i++) {
        if (strcmp(username, students[i].username) == 0 && strcmp(password, students[i].password) == 0) {
            printf("Login successful!\n");
            take_exam();
            return;
        }
    }
    printf("Invalid username or password.\n");
}

void load_questions() {
    // Sample questions (in a real application, this could be from a file or database)
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Lisbon");
    questions[0].answer_index = 2;

    strcpy(questions[1].question, "What is 2 + 2?");
    strcpy(questions[1].options[0], "3");
    strcpy(questions[1].options[1], "4");
    strcpy(questions[1].options[2], "5");
    strcpy(questions[1].options[3], "6");
    questions[1].answer_index = 1;

    // Add more questions as needed
    question_count = 2; // Total questions loaded
}

void take_exam() {
    int score = 0;

    printf("\n--- Starting the Exam ---\n");
    for (int i = 0; i < question_count; i++) {
        printf("%s\n", questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%d. %s\n", j + 1, questions[i].options[j]);
        }
        
        int choice;
        printf("Select your answer (1-4): ");
        scanf("%d", &choice);
        if (choice - 1 == questions[i].answer_index) {
            score++;
        }
    }
    display_results(score);
}

void display_results(int score) {
    printf("\nYour score: %d out of %d\n", score, question_count);
    float percentage = ((float)score / question_count) * 100;
    printf("Percentage: %.2f%%\n", percentage);
    if (percentage >= 50) {
        printf("You passed!\n");
    } else {
        printf("You failed. Better luck next time!\n");
    }
}