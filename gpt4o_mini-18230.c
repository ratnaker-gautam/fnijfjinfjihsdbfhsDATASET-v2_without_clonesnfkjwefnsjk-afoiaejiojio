//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_USERS 5
#define MAX_NAME_LENGTH 20

typedef struct {
    char userName[MAX_NAME_LENGTH];
    int lightStatus; // 0 = OFF, 1 = ON
    int brightness; // 0 to 100
} User;

User users[MAX_USERS];
pthread_mutex_t lock;

void initializeUsers() {
    for (int i = 0; i < MAX_USERS; i++) {
        snprintf(users[i].userName, MAX_NAME_LENGTH, "User%d", i + 1);
        users[i].lightStatus = 0;
        users[i].brightness = 0;
    }
}

void *controlLights(void *arg) {
    int userIndex = *(int *)arg;
    char command[100];

    while (1) {
        printf("%s, enter command (ON, OFF, BRIGHTNESS <0-100>, STATUS, QUIT): ", users[userIndex].userName);
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        pthread_mutex_lock(&lock);
        
        if (strncmp(command, "ON", 2) == 0) {
            printf("%s turned the lights ON.\n", users[userIndex].userName);
            users[userIndex].lightStatus = 1;
            users[userIndex].brightness = 100; // Default to max brightness
        } else if (strncmp(command, "OFF", 3) == 0) {
            printf("%s turned the lights OFF.\n", users[userIndex].userName);
            users[userIndex].lightStatus = 0;
            users[userIndex].brightness = 0;
        } else if (strncmp(command, "BRIGHTNESS", 10) == 0) {
            int brightnessLevel;
            sscanf(command + 11, "%d", &brightnessLevel);
            if (brightnessLevel >= 0 && brightnessLevel <= 100) {
                printf("%s set brightness to %d.\n", users[userIndex].userName, brightnessLevel);
                users[userIndex].brightness = brightnessLevel;
            } else {
                printf("Invalid brightness level. Please enter a value from 0 to 100.\n");
            }
        } else if (strncmp(command, "STATUS", 6) == 0) {
            printf("Status for %s: Light is %s, Brightness is %d%%.\n", users[userIndex].userName,
                   users[userIndex].lightStatus ? "ON" : "OFF", users[userIndex].brightness);
        } else if (strncmp(command, "QUIT", 4) == 0) {
            printf("%s has left the control panel.\n", users[userIndex].userName);
            pthread_mutex_unlock(&lock);
            break;
        } else {
            printf("Invalid command. Try again.\n");
        }

        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main() {
    pthread_t threads[MAX_USERS];
    int userIndices[MAX_USERS];

    pthread_mutex_init(&lock, NULL);
    
    initializeUsers();

    for (int i = 0; i < MAX_USERS; i++) {
        userIndices[i] = i;
        pthread_create(&threads[i], NULL, controlLights, &userIndices[i]);
    }

    for (int i = 0; i < MAX_USERS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}