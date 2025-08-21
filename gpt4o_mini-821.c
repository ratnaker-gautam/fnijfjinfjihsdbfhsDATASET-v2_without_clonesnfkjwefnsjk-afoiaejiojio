//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define NUM_INVITATIONS 5
#define NUM_FOOD_ITEMS 3
#define NUM_DECORATIONS 4

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    int id;
    char *message;
} Invite;

typedef struct {
    int id;
} Food;

typedef struct {
    int id;
} Decoration;

void *send_invitation(void *arg) {
    Invite *invite = (Invite *)arg;
    
    pthread_mutex_lock(&mutex);
    printf("Sending invitation #%d: %s\n", invite->id, invite->message);
    pthread_mutex_unlock(&mutex);
    
    sleep(rand() % 3 + 1); // Simulate sending time
    printf("Invitation #%d sent!\n", invite->id);
    return NULL;
}

void *prepare_food(void *arg) {
    Food *food = (Food *)arg;
    
    pthread_mutex_lock(&mutex);
    printf("Preparing food item #%d...\n", food->id);
    pthread_mutex_unlock(&mutex);
    
    sleep(rand() % 3 + 1); // Simulate preparing time
    printf("Food item #%d ready!\n", food->id);
    return NULL;
}

void *decorate(void *arg) {
    Decoration *decoration = (Decoration *)arg;
    
    pthread_mutex_lock(&mutex);
    printf("Decorating with item #%d...\n", decoration->id);
    pthread_mutex_unlock(&mutex);
    
    sleep(rand() % 3 + 1); // Simulate decorating time
    printf("Decoration item #%d set up!\n", decoration->id);
    return NULL;
}

int main() {
    pthread_t threads[NUM_INVITATIONS + NUM_FOOD_ITEMS + NUM_DECORATIONS];

    // Array of invitations
    Invite invites[NUM_INVITATIONS];
    for (int i = 0; i < NUM_INVITATIONS; i++) {
        invites[i].id = i + 1;
        invites[i].message = "You're invited to a surprise party!";
        pthread_create(&threads[i], NULL, send_invitation, (void *)&invites[i]);
    }

    // Array of food preparations
    Food foods[NUM_FOOD_ITEMS];
    for (int i = 0; i < NUM_FOOD_ITEMS; i++) {
        foods[i].id = i + 1;
        pthread_create(&threads[NUM_INVITATIONS + i], NULL, prepare_food, (void *)&foods[i]);
    }

    // Array of decorations
    Decoration decorations[NUM_DECORATIONS];
    for (int i = 0; i < NUM_DECORATIONS; i++) {
        decorations[i].id = i + 1;
        pthread_create(&threads[NUM_INVITATIONS + NUM_FOOD_ITEMS + i], NULL, decorate, (void *)&decorations[i]);
    }

    // Waiting for all threads to finish
    for (int i = 0; i < NUM_INVITATIONS + NUM_FOOD_ITEMS + NUM_DECORATIONS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nSurprise party is ready! 🎉 All elements have been completed! 🎉\n");
    
    pthread_mutex_destroy(&mutex);
    return 0;
}