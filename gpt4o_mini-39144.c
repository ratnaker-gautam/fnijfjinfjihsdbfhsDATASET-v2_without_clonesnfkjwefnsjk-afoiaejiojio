//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_QUESTIONS 50
#define MAX_OPTIONS 4
#define MAX_LENGTH 100

typedef struct {
    char username[MAX_LENGTH];
    char password[MAX_LENGTH];
    int isAdmin;
} User;

typedef struct {
    char question[MAX_LENGTH];
    char options[MAX_OPTIONS][MAX_LENGTH];
    int correctOption; // Index of the correct option
} Question;

User users[MAX_USERS];
Question questions[MAX_QUESTIONS];
int userCount = 0;
int questionCount = 0;

void addUser();
void addQuestion();
void startExam(const char* username);
void displayResults(int score);
int authenticate(char* username, char* password);
void loadQuestions();
int takeExam();

int main() {
    loadQuestions();
    
    int choice;
    while (1) {
        printf("Online Examination System\n");
        printf("1. Register User\n");
        printf("2. Start Exam\n");
        printf("3. Admin Menu\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character
        
        switch (choice) {
            case 1:
                addUser();
                break;
            case 2: {
                char username[MAX_LENGTH];
                char password[MAX_LENGTH];
                printf("Enter your username: ");
                fgets(username, MAX_LENGTH, stdin);
                username[strcspn(username, "\n")] = 0;
                printf("Enter your password: ");
                fgets(password, MAX_LENGTH, stdin);
                password[strcspn(password, "\n")] = 0;
                if (authenticate(username, password)) {
                    startExam(username);
                } else {
                    printf("Authentication Failed!\n");
                }
                break;
            }
            case 3:
                addQuestion();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
        }
    }
    return 0;
}

void addUser() {
    User newUser;
    printf("Enter username: ");
    fgets(newUser.username, MAX_LENGTH, stdin);
    newUser.username[strcspn(newUser.username, "\n")] = 0;
    
    printf("Enter password: ");
    fgets(newUser.password, MAX_LENGTH, stdin);
    newUser.password[strcspn(newUser.password, "\n")] = 0;
    
    printf("Is Admin? (1 for Yes, 0 for No): ");
    scanf("%d", &newUser.isAdmin);
    getchar(); // Consume newline character
    
    users[userCount++] = newUser;
    printf("User registered successfully!\n");
}

void addQuestion() {
    if (questionCount >= MAX_QUESTIONS) {
        printf("Maximum question limit reached.\n");
        return;
    }
    
    Question newQuestion;
    printf("Enter question: ");
    fgets(newQuestion.question, MAX_LENGTH, stdin);
    newQuestion.question[strcspn(newQuestion.question, "\n")] = 0;
    
    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("Enter option %d: ", i + 1);
        fgets(newQuestion.options[i], MAX_LENGTH, stdin);
        newQuestion.options[i][strcspn(newQuestion.options[i], "\n")] = 0;
    }

    printf("Enter the correct option (1 - %d): ", MAX_OPTIONS);
    scanf("%d", &newQuestion.correctOption);
    getchar(); // Consume newline character
    
    questions[questionCount++] = newQuestion;
    printf("Question added successfully!\n");
}

int authenticate(char* username, char* password) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 && strcmp(users[i].password, password) == 0) {
            return 1; // Authentication successful
        }
    }
    return 0; // Authentication failed
}

void startExam(const char* username) {
    printf("Starting exam for user: %s\n", username);
    int score = takeExam();
    displayResults(score);
}

int takeExam() {
    int score = 0;
    for (int i = 0; i < questionCount; i++) {
        printf("Q%d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j + 1, questions[i].options[j]);
        }
        int answer;
        printf("Your answer (1-%d): ", MAX_OPTIONS);
        scanf("%d", &answer);
        if (answer == questions[i].correctOption) {
            score++;
        }
        printf("\n");
    }
    return score;
}

void displayResults(int score) {
    printf("You scored %d out of %d questions!\n", score, questionCount);
}

void loadQuestions() {
    // Add some default questions for demonstration
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Lisbon");
    questions[0].correctOption = 3; // Paris

    strcpy(questions[1].question, "What is 2 + 2?");
    strcpy(questions[1].options[0], "3");
    strcpy(questions[1].options[1], "4");
    strcpy(questions[1].options[2], "5");
    strcpy(questions[1].options[3], "6");
    questions[1].correctOption = 2; // 4

    questionCount = 2; // Set the number of initially loaded questions
}