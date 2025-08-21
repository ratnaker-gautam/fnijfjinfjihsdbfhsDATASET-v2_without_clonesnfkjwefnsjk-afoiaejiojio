//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_USERS 100
#define MAX_NAME_LEN 50
#define MAX_EXERCISES 10

typedef struct {
    char username[MAX_NAME_LEN];
    int steps;
    int calories;
    float distance; // in kilometers
} UserData;

typedef struct {
    UserData users[MAX_USERS];
    int userCount;
    pthread_mutex_t userLock;
} TrackerSystem;

TrackerSystem tracker;

void* userFunction(void* arg) {
    int userId = *((int*)arg);
    int steps, calories;
    float distance;

    // Simulating fitness tracking data
    for(int i = 0; i < MAX_EXERCISES; ++i) {
        sleep(1); // Simulate time between activities

        steps = rand() % 100 + 1; // Random steps
        calories = steps * 0.04; // Assuming 0.04 calories per step
        distance = steps * 0.000762; // Convert steps to kilometers

        pthread_mutex_lock(&tracker.userLock);
        tracker.users[userId].steps += steps;
        tracker.users[userId].calories += calories;
        tracker.users[userId].distance += distance;
        pthread_mutex_unlock(&tracker.userLock);
        
        printf("%s: %d steps, %d calories, %.2f km\n", 
                tracker.users[userId].username,
                steps, calories, distance);
    }

    return NULL;
}

void initTracker() {
    tracker.userCount = 0;
    pthread_mutex_init(&tracker.userLock, NULL);
}

void addUser(const char* username) {
    if(tracker.userCount < MAX_USERS) {
        strcpy(tracker.users[tracker.userCount].username, username);
        tracker.users[tracker.userCount].steps = 0;
        tracker.users[tracker.userCount].calories = 0;
        tracker.users[tracker.userCount].distance = 0.0;
        tracker.userCount++;
    } else {
        printf("Maximum user limit reached.\n");
    }
}

void displayUserStats() {
    printf("\nUser Statistics:\n");
    printf("----------------------------------------------------\n");
    for(int i = 0; i < tracker.userCount; i++) {
        printf("User: %s | Steps: %d | Calories: %d | Distance: %.2f km\n",
                tracker.users[i].username,
                tracker.users[i].steps,
                tracker.users[i].calories,
                tracker.users[i].distance);
    }
    printf("----------------------------------------------------\n");
}

int main() {
    pthread_t userThreads[MAX_USERS];
    int userIds[MAX_USERS];
    
    srand(time(NULL));
    initTracker();

    // Add users to the tracker
    addUser("Alice");
    addUser("Bob");
    addUser("Charlie");
    
    // Start user threads
    for(int i = 0; i < tracker.userCount; i++) {
        userIds[i] = i;
        pthread_create(&userThreads[i], NULL, userFunction, &userIds[i]);
    }
    
    // Wait for threads to complete
    for(int i = 0; i < tracker.userCount; i++) {
        pthread_join(userThreads[i], NULL);
    }

    // Display user statistics
    displayUserStats();

    // Clean up
    pthread_mutex_destroy(&tracker.userLock);
    
    return 0;
}