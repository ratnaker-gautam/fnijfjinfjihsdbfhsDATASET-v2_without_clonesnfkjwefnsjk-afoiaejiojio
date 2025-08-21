//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_QUESTIONS 5
#define MAX_USERS 10
#define MAX_OPTION_LENGTH 50

typedef struct {
    int id;
    int score;
} UserData;

typedef struct {
    char question[256];
    char options[4][MAX_OPTION_LENGTH];
    int correctAnswer;
} Question;

pthread_mutex_t lock;
Question questions[MAX_QUESTIONS];
UserData users[MAX_USERS];

void initializeQuestions() {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "1. Paris");
    strcpy(questions[0].options[1], "2. London");
    strcpy(questions[0].options[2], "3. Berlin");
    strcpy(questions[0].options[3], "4. Madrid");
    questions[0].correctAnswer = 1;

    strcpy(questions[1].question, "What is 2 + 2?");
    strcpy(questions[1].options[0], "1. 3");
    strcpy(questions[1].options[1], "2. 4");
    strcpy(questions[1].options[2], "3. 5");
    strcpy(questions[1].options[3], "4. 6");
    questions[1].correctAnswer = 2;

    strcpy(questions[2].question, "What is the boiling point of water?");
    strcpy(questions[2].options[0], "1. 50 degrees");
    strcpy(questions[2].options[1], "2. 100 degrees");
    strcpy(questions[2].options[2], "3. 150 degrees");
    strcpy(questions[2].options[3], "4. 200 degrees");
    questions[2].correctAnswer = 2;

    // Add more questions as needed
}

void *takeExam(void *arg) {
    UserData *userData = (UserData *)arg;
    int userId = userData->id;
    userData->score = 0;

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        pthread_mutex_lock(&lock);
        printf("User %d: %s\n", userId, questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%s\n", questions[i].options[j]);
        }

        int answer;
        printf("Enter your answer (1-4): ");
        scanf("%d", &answer);
        if (answer == questions[i].correctAnswer) {
            userData->score++;
            printf("Correct!\n");
        } else {
            printf("Incorrect. The correct answer was: %d.\n", questions[i].correctAnswer);
        }
        pthread_mutex_unlock(&lock);
    }
    printf("User %d completed the exam with score %d/%d.\n", userId, userData->score, MAX_QUESTIONS);
    return NULL;
}

int main() {
    pthread_t threads[MAX_USERS];
    pthread_mutex_init(&lock, NULL);
    initializeQuestions();

    for (int i = 0; i < MAX_USERS; i++) {
        users[i].id = i + 1;
        if (pthread_create(&threads[i], NULL, takeExam, &users[i]) != 0) {
            fprintf(stderr, "Error creating thread for user %d\n", i + 1);
            return 1;
        }
        // Sleep to simulate some delay between users starting the exam
        sleep(1);
    }

    for (int i = 0; i < MAX_USERS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}