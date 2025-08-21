//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define MAX_ADVENTURERS 10
#define MAX_STORY_LENGTH 100

// Structure to hold the information of each adventurer
typedef struct {
    int id;
    char story[MAX_STORY_LENGTH];
} Adventurer;

// Function to simulate an adventurer telling a story
void *tell_story(void *arg) {
    Adventurer *adv = (Adventurer *)arg;
    
    // Simulate the time taken to tell a story
    sleep(rand() % 3 + 1);
    
    printf("Adventurer %d: \"Once upon a time...\n", adv->id);
    snprintf(adv->story, MAX_STORY_LENGTH, "Adventurer %d's tale of bravery!", adv->id);
    printf("Adventurer %d finished their story: %s\"\n", adv->id, adv->story);
    
    return NULL;
}

// Function to create adventures and tell their stories
void create_adventurers(pthread_t *threads, Adventurer *adventurers, int count) {
    for (int i = 0; i < count; i++) {
        adventurers[i].id = i + 1;
        pthread_create(&threads[i], NULL, tell_story, (void *)&adventurers[i]);
    }
}

// Function to join all the threads
void join_adventurers(pthread_t *threads, int count) {
    for (int i = 0; i < count; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main() {
    srand(time(NULL)); // Seed for random story length simulation
    pthread_t threads[MAX_ADVENTURERS];
    Adventurer adventurers[MAX_ADVENTURERS];

    printf("Welcome to the Tavern of Tales!\n");
    int adventurer_count = 5; // Set the number of adventurers

    create_adventurers(threads, adventurers, adventurer_count);
    join_adventurers(threads, adventurer_count);

    printf("All adventurers have finished telling their stories.\n");
    printf("The tavern is filled with laughter and tales of old.\n");

    return 0;
}