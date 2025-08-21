//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_USERS 10
#define MAX_NAME_LEN 50
#define MAX_ACTIVITY_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    int steps;
    int calories;
    int distance;  // in meters
    pthread_mutex_t lock;
} User;

User users[MAX_USERS];
int user_count = 0;

void* update_activity(void* arg) {
    User* user = (User*)arg;

    for (int i = 0; i < 10; i++) {
        sleep(1);  // Simulate time passage
        pthread_mutex_lock(&user->lock);
        user->steps += rand() % 100;        // Random steps
        user->calories += rand() % 10;      // Random calories burned
        user->distance += (rand() % 50);    // Random distance
        pthread_mutex_unlock(&user->lock);
    }

    return NULL;
}

void display_user_activity(User* user) {
    pthread_mutex_lock(&user->lock);
    printf("User: %s | Steps: %d | Calories: %d | Distance: %d meters\n", 
           user->name, user->steps, user->calories, user->distance);
    pthread_mutex_unlock(&user->lock);
}

void* display_all_users(void* arg) {
    while (1) {
        sleep(2);
        printf("\nCurrent Activity Status:\n");
        for (int i = 0; i < user_count; i++) {
            display_user_activity(&users[i]);
        }
        printf("\n");
    }
    return NULL;
}

void initialize_user(User* user, const char* name) {
    strncpy(user->name, name, MAX_NAME_LEN);
    user->steps = 0;
    user->calories = 0;
    user->distance = 0;
    pthread_mutex_init(&user->lock, NULL);
}

int main() {
    pthread_t threads[MAX_USERS];
    pthread_t display_thread;
    
    printf("Welcome to the Multiplayer Fitness Tracker\n");
    
    // Initialize users
    while (user_count < MAX_USERS) {
        char name[MAX_NAME_LEN];
        printf("Enter user name (or 'exit' to finish): ");
        fgets(name, MAX_NAME_LEN, stdin);

        name[strcspn(name, "\n")] = 0;  // Remove newline character
        if (strcmp(name, "exit") == 0) {
            break;
        }
        
        initialize_user(&users[user_count], name);
        pthread_create(&threads[user_count], NULL, update_activity, &users[user_count]);
        user_count++;
    }

    // Start display thread
    pthread_create(&display_thread, NULL, display_all_users, NULL);

    // Wait for threads to finish
    for (int i = 0; i < user_count; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // This point should never be reached since display thread is infinite loop
    pthread_cancel(display_thread);
    return 0;
}