//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_FACTORS 5
#define MAX_LENGTH 256

const char* elements[] = {
    "aliens", "government", "global warming", "software updates", "time travelers",
    "secret societies", "media control", "5G networks", "chemtrails", "the moon landing"
};

const char* actions[] = {
    "are manipulating", "are monitoring", "have hidden", "are creating", "are suppressing",
    "have infiltrated", "will expose", "have warned about", "are experimenting with", "are controlling"
};

const char* results[] = {
    "to distract us", "to hide the truth", "to alter our reality", "to take over the world",
    "to keep us asleep", "to provoke a war", "to confuse our understanding", "to gain power",
    "to change history", "to exploit resources"
};

char conspiracyTheories[MAX_THEORIES][MAX_LENGTH];
int theoryCount = 0;
pthread_mutex_t lock;

void* generateTheory(void* arg) {
    char theory[MAX_LENGTH];
    int idx = *((int*)arg);
    
    // Random elements of conspiracy
    const char* element = elements[rand() % (sizeof(elements) / sizeof(elements[0]))];
    const char* action = actions[rand() % (sizeof(actions) / sizeof(actions[0]))];
    const char* result = results[rand() % (sizeof(results) / sizeof(results[0]))];
    
    snprintf(theory, sizeof(theory), "%s %s %s.", element, action, result);
    
    // Locking the shared resource
    pthread_mutex_lock(&lock);
    if (theoryCount < MAX_THEORIES) {
        strncpy(conspiracyTheories[theoryCount], theory, MAX_LENGTH);
        theoryCount++;
    }
    pthread_mutex_unlock(&lock);
    
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t threads[MAX_THEORIES];
    int indices[MAX_THEORIES];

    // Initialize the mutex
    pthread_mutex_init(&lock, NULL);

    // Create multiple threads to generate theories
    for (int i = 0; i < MAX_THEORIES; i++) {
        indices[i] = i;
        pthread_create(&threads[i], NULL, generateTheory, &indices[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_THEORIES; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print generated conspiracy theories
    printf("Generated Conspiracy Theories:\n");
    for (int i = 0; i < theoryCount; i++) {
        printf("%d. %s\n", i + 1, conspiracyTheories[i]);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&lock);
    
    return 0;
}