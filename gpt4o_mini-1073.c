//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_USERS 100
#define MAX_LENGTH 50 

typedef struct {
    char question[MAX_LENGTH];
    char options[4][MAX_LENGTH];
    int correct_option; // 0-indexed option.
} Question;

typedef struct {
    char username[MAX_LENGTH];
    int score;
} User;

Question questions[MAX_QUESTIONS];
User users[MAX_USERS];
int user_count = 0;

void add_question(int index, const char* q, const char* opt1, const char* opt2, const char* opt3, const char* opt4, int correct) {
    strcpy(questions[index].question, q);
    strcpy(questions[index].options[0], opt1);
    strcpy(questions[index].options[1], opt2);
    strcpy(questions[index].options[2], opt3);
    strcpy(questions[index].options[3], opt4);
    questions[index].correct_option = correct;
}

void register_user() {
    if (user_count >= MAX_USERS) {
        printf("User limit reached!\n");
        return;
    }
    printf("Enter username: ");
    scanf("%s", users[user_count].username);
    users[user_count].score = 0; // Initialize score to 0
    user_count++;
}

void display_question(Question q, int index) {
    printf("Q%d: %s\n", index + 1, q.question);
    for (int i = 0; i < 4; i++) {
        printf("   %d. %s\n", i + 1, q.options[i]);
    }
}

void take_exam() {
    for (int i = 0; i < user_count; i++) {
        printf("\n%s, it's time for the exam!\n", users[i].username);
        for (int j = 0; j < MAX_QUESTIONS; j++) {
            display_question(questions[j], j);
            int answer;
            printf("Your answer (1-4): ");
            scanf("%d", &answer);
            if (answer - 1 == questions[j].correct_option) {
                printf("Correct!\n");
                users[i].score++;
            } else {
                printf("Wrong! The correct answer was: %s\n", questions[j].options[questions[j].correct_option]);
            }
        }
        printf("Your score is: %d/%d\n", users[i].score, MAX_QUESTIONS);
    }
}

void display_statistics() {
    printf("\n--- Exam Statistics ---\n");
    for (int i = 0; i < user_count; i++) {
        printf("User: %s, Score: %d\n", users[i].username, users[i].score);
    }
    double total_score = 0;
    for (int i = 0; i < user_count; i++) {
        total_score += users[i].score;
    }
    printf("Average score: %.2f\n", total_score / user_count);
}

int main() {
    // Adding questions
    add_question(0, "What is the capital of France?", "Paris", "London", "Berlin", "Madrid", 0);
    add_question(1, "What is 2 + 2?", "3", "4", "5", "6", 1);
    add_question(2, "Which planet is known as the Red Planet?", "Venus", "Mars", "Jupiter", "Saturn", 1);
    add_question(3, "What is the largest ocean on Earth?", "Atlantic", "Indian", "Arctic", "Pacific", 3);
    add_question(4, "What is the smallest prime number?", "0", "1", "2", "3", 2);

    int choice;
    do {
        printf("\n--- Online Examination System ---\n");
        printf("1. Register User\n");
        printf("2. Take Exam\n");
        printf("3. Display Statistics\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                register_user();
                break;
            case 2:
                take_exam();
                break;
            case 3:
                display_statistics();
                break;
            case 4:
                printf("Exiting the system.\n");
                break;
            default:
                printf("Invalid choice! Please select again.\n");
        }
    } while (choice != 4);

    return 0;
}