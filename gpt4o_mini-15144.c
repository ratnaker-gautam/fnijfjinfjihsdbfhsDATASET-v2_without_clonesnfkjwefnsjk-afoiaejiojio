//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_QUESTIONS 10
#define USERNAME_SIZE 30
#define PASSWORD_SIZE 30
#define QUESTION_SIZE 100
#define OPTION_SIZE 20

typedef struct {
    char username[USERNAME_SIZE];
    char password[PASSWORD_SIZE];
} User;

typedef struct {
    char question[QUESTION_SIZE];
    char options[4][OPTION_SIZE];
    int correctOption; 
} Question;

User users[MAX_USERS];
int userCount = 0;

Question questions[MAX_QUESTIONS];
int questionCount = 0;

void registerUser() {
    if (userCount >= MAX_USERS) {
        printf("User limit reached!\n");
        return;
    }
    User newUser;
    printf("Enter username: ");
    scanf("%s", newUser.username);
    printf("Enter password: ");
    scanf("%s", newUser.password);
    users[userCount++] = newUser;
    printf("Registration successful!\n");
}

int loginUser() {
    char username[USERNAME_SIZE], password[PASSWORD_SIZE];
    printf("Enter username: ");
    scanf("%s", username);
    printf("Enter password: ");
    scanf("%s", password);
    
    for (int i = 0; i < userCount; i++) {
        if (strcmp(username, users[i].username) == 0 && strcmp(password, users[i].password) == 0) {
            return i; // Return the index of the logged-in user
        }
    }
    printf("Invalid username or password!\n");
    return -1;
}

void loadQuestions() {
    // Sample questions
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Rome");
    questions[0].correctOption = 2;

    strcpy(questions[1].question, "What is 2 + 2?");
    strcpy(questions[1].options[0], "3");
    strcpy(questions[1].options[1], "4");
    strcpy(questions[1].options[2], "5");
    strcpy(questions[1].options[3], "6");
    questions[1].correctOption = 1;

    questionCount = 2; // Number of loaded questions
}

void takeQuiz(int userIndex) {
    int score = 0;
    printf("Starting quiz...\n");

    for (int i = 0; i < questionCount; i++) {
        printf("%s\n", questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%d. %s\n", j + 1, questions[i].options[j]);
        }
        
        int answer;
        printf("Your answer (1-4): ");
        scanf("%d", &answer);

        if (answer - 1 == questions[i].correctOption) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer is %d. %s\n", questions[i].correctOption + 1, questions[i].options[questions[i].correctOption]);
        }
    }

    printf("Quiz completed! Your score: %d out of %d\n", score, questionCount);
}

int main() {
    loadQuestions();

    while (1) {
        printf("\nOnline Examination System\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2: {
                int userIndex = loginUser();
                if (userIndex != -1) {
                    takeQuiz(userIndex);
                }
                break;
            }
            case 3:
                printf("Exiting the system. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}