//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <time.h>

#define NUM_PARTS 5
#define MAX_LENGTH 256

const char *subjects[] = {
    "aliens",
    "government",
    "big pharma",
    "the internet",
    "celebrities"
};

const char *verbs[] = {
    "control",
    "manipulate",
    "monitor",
    "influence",
    "observe"
};

const char *objects[] = {
    "our thoughts",
    "the weather",
    "the economy",
    "health",
    "social media"
};

char conspiracy_theories[NUM_PARTS][MAX_LENGTH];
pthread_mutex_t mutex;

void *generate_part(void *arg) {
    int index = *(int *)arg;
    srand(time(NULL) ^ (pthread_self() + index)); // Seed rand with unique value for each thread

    int subject_index = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int verb_index = rand() % (sizeof(verbs) / sizeof(verbs[0]));
    int object_index = rand() % (sizeof(objects) / sizeof(objects[0]));

    pthread_mutex_lock(&mutex);
    snprintf(conspiracy_theories[index], MAX_LENGTH, 
             "The %s %s %s.", subjects[subject_index], verbs[verb_index], objects[object_index]);
    pthread_mutex_unlock(&mutex);
    
    return NULL;
}

void generate_conspiracy_theory() {
    pthread_t threads[NUM_PARTS];
    int indices[NUM_PARTS];

    for (int i = 0; i < NUM_PARTS; i++) {
        indices[i] = i;
        pthread_create(&threads[i], NULL, generate_part, &indices[i]);
    }

    for (int i = 0; i < NUM_PARTS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Generated Conspiracy Theory:\n");
    for (int i = 0; i < NUM_PARTS; i++) {
        printf("%s ", conspiracy_theories[i]);
    }
    printf("\n");
}

int main() {
    pthread_mutex_init(&mutex, NULL);
    
    generate_conspiracy_theory();

    pthread_mutex_destroy(&mutex);
    return 0;
}