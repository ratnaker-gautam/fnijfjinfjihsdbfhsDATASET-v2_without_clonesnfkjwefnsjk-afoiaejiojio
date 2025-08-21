//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 5
#define MAX_LENGTH 256

const char *subjects[] = {
    "aliens", "the government", "big corporations", "the media", 
    "global warming", "the moon landing", "chemtrails", "the Illuminati"
};

const char *actions[] = {
    "are hiding", "want to control", "are experimenting on", 
    "will soon reveal", "have a secret agenda against", 
    "manipulated the public perception of", "created"
};

const char *objects[] = {
    "our minds", "the weather", "the economy", 
    "the internet", "human evolution", "the moon landing"
};

void *generate_conspiracy_theory(void *arg) {
    char theory[MAX_LENGTH];
    int subject_index = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int action_index = rand() % (sizeof(actions) / sizeof(actions[0]));
    int object_index = rand() % (sizeof(objects) / sizeof(objects[0]));

    snprintf(theory, sizeof(theory), "It is believed that %s %s %s.", 
             subjects[subject_index], actions[action_index], objects[object_index]);
    
    printf("Conspiracy Theory: %s\n", theory);
    
    return NULL;
}

void *user_interaction(void *arg) {
    char response[10];
    while (1) {
        printf("Do you want to generate another conspiracy theory? (yes/no): ");
        fgets(response, sizeof(response), stdin);
        response[strcspn(response, "\n")] = 0; // Remove newline
        
        if (strcmp(response, "no") == 0) {
            printf("Ending the conspiracy generator...\n");
            pthread_exit(NULL);
        }
    }
}

int main() {
    srand(time(NULL));
    pthread_t threads[NUM_THREADS];
    pthread_t interaction_thread;
    
    // Create user interaction thread
    pthread_create(&interaction_thread, NULL, user_interaction, NULL);
    
    // Generate conspiracy theories in separate threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, generate_conspiracy_theory, NULL);
        // Adding a small sleep to stagger the output a bit
        usleep(500000); // Sleep for half a second
    }
    
    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // Wait for user interaction thread
    pthread_join(interaction_thread, NULL);
    
    printf("All threads have completed. Goodbye!\n");
    return 0;
}