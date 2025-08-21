//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_USERS 100
#define MAX_QUESTIONS 5
#define QUESTION_LENGTH 256
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} User;

typedef struct {
    char question[QUESTION_LENGTH];
    char answer[QUESTION_LENGTH];
} QuizQuestion;

User users[MAX_USERS];
int user_count = 0;
QuizQuestion questions[MAX_QUESTIONS];
int quiz_taken = 0;

pthread_mutex_t user_mutex;

void *register_user(void *arg) {
    char name[MAX_NAME_LENGTH];
    printf("Register User (Enter name): ");
    scanf("%s", name);

    pthread_mutex_lock(&user_mutex);
    if (user_count < MAX_USERS) {
        strcpy(users[user_count].name, name);
        users[user_count].score = 0;
        user_count++;
        printf("User registered successfully: %s\n", name);
    } else {
        printf("User registration failed: Maximum users reached.\n");
    }
    pthread_mutex_unlock(&user_mutex);

    return NULL;
}

void *take_quiz(void *arg) {
    int user_index = *(int *)arg;
    int score = 0;

    printf("Starting quiz for %s...\n", users[user_index].name);
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("Question %d: %s\n", i + 1, questions[i].question);
        printf("Your Answer: ");
        char answer[QUESTION_LENGTH];
        scanf("%s", answer);

        if (strcmp(answer, questions[i].answer) == 0) {
            score++;
            printf("Correct!\n");
        } else {
            printf("Wrong! Correct answer was: %s\n", questions[i].answer);
        }
    }

    pthread_mutex_lock(&user_mutex);
    users[user_index].score = score;
    quiz_taken++;
    pthread_mutex_unlock(&user_mutex);

    printf("%s completed the quiz with score: %d/%d\n", users[user_index].name, score, MAX_QUESTIONS);
    return NULL;
}

void load_quiz() {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].answer, "Paris");
    strcpy(questions[1].question, "What is 2 + 2?");
    strcpy(questions[1].answer, "4");
    strcpy(questions[2].question, "What is the color of the sky?");
    strcpy(questions[2].answer, "blue");
    strcpy(questions[3].question, "What is the largest mammal?");
    strcpy(questions[3].answer, "blue whale");
    strcpy(questions[4].question, "What planet is known as the Red Planet?");
    strcpy(questions[4].answer, "Mars");
}

int main() {
    pthread_t threads[MAX_USERS];
    int user_indices[MAX_USERS];
    pthread_mutex_init(&user_mutex, NULL);

    load_quiz();

    while (1) {
        printf("\nOnline Examination System:\n");
        printf("1. Register User\n");
        printf("2. Take Quiz\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        int option;
        scanf("%d", &option);

        switch (option) {
            case 1: {
                pthread_create(&threads[user_count], NULL, register_user, NULL);
                pthread_join(threads[user_count], NULL);
                break;
            }
            case 2: {
                if (quiz_taken >= user_count) {
                    printf("All users have taken the quiz.\n");
                } else {
                    printf("Select user index to take quiz (0 to %d): ", user_count - 1);
                    int user_index;
                    scanf("%d", &user_index);
                    if (user_index >= 0 && user_index < user_count) {
                        user_indices[quiz_taken] = user_index;
                        pthread_create(&threads[quiz_taken], NULL, take_quiz, &user_indices[quiz_taken]);
                    } else {
                        printf("Invalid user index.\n");
                    }
                    break;
                }
            }
            case 3:
                pthread_mutex_destroy(&user_mutex);
                exit(0);
            default:
                printf("Invalid option. Try again.\n");
        }
    }

    return 0;
}