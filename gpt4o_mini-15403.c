//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_USERS 10
#define MAX_QUESTIONS 5

typedef struct {
    int user_id;
    int score;
} User;

typedef struct {
    User user;
    char answers[MAX_QUESTIONS];
} ExamSession;

pthread_mutex_t lock;
ExamSession sessions[MAX_USERS];

const char correct_answers[] = {'A', 'C', 'B', 'D', 'A'};

void* take_exam(void* arg) {
    ExamSession* session = (ExamSession*)arg;
    printf("User %d: Starting the exam...\n", session->user.user_id);
    sleep(1); // Simulating time taken to answer questions

    // Randomly fill in answers (as an example)
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        session->answers[i] = 'A' + (rand() % 4); // Random answer between 'A' to 'D'
        printf("User %d: Answering question %d with %c\n", session->user.user_id, i + 1, session->answers[i]);
        sleep(1); // Simulating time delay
    }

    // Calculate score
    int score = 0;
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        if (session->answers[i] == correct_answers[i]) {
            score++;
        }
    }
    
    pthread_mutex_lock(&lock);
    session->user.score = score;
    pthread_mutex_unlock(&lock);

    printf("User %d: Exam complete. Score: %d/%d\n", session->user.user_id, session->user.score, MAX_QUESTIONS);
    return NULL;
}

int main() {
    pthread_t threads[MAX_USERS];
    pthread_mutex_init(&lock, NULL);
    
    for (int i = 0; i < MAX_USERS; i++) {
        sessions[i].user.user_id = i + 1;
        sessions[i].user.score = 0;
        
        // Creating threads for each user
        if (pthread_create(&threads[i], NULL, take_exam, &sessions[i]) != 0) {
            fprintf(stderr, "Error creating thread for user %d\n", i + 1);
            exit(1);
        }
    }

    // Joining the threads
    for (int i = 0; i < MAX_USERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Displaying final scores
    printf("\nFinal Scores:\n");
    for (int i = 0; i < MAX_USERS; i++) {
        printf("User %d: Score: %d/%d\n", sessions[i].user.user_id, sessions[i].user.score, MAX_QUESTIONS);
    }
    
    pthread_mutex_destroy(&lock);
    return 0;
}