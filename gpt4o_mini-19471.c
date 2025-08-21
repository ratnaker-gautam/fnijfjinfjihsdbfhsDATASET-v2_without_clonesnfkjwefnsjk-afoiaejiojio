//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Forward declaration of the functions
void* romeo_thread(void* arg);
void* juliet_thread(void* arg);
void* fate_thread(void* arg);

// A structure to represent the lovers' tragic story
typedef struct {
    pthread_mutex_t* lock;
    int scene;
} Story;

// Main function
int main() {
    pthread_t romeo, juliet, fate;
    pthread_mutex_t lock;
    
    // Initial scene is set
    Story story;
    story.scene = 0;
    story.lock = &lock;

    // Initialize the mutex
    pthread_mutex_init(&lock, NULL);

    // Create the threads for Romeo, Juliet, and Fate
    pthread_create(&romeo, NULL, romeo_thread, (void*)&story);
    pthread_create(&juliet, NULL, juliet_thread, (void*)&story);
    pthread_create(&fate, NULL, fate_thread, (void*)&story);

    // Join the threads
    pthread_join(romeo, NULL);
    pthread_join(juliet, NULL);
    pthread_join(fate, NULL);

    // Destroy the mutex
    pthread_mutex_destroy(&lock);
    
    return 0;
}

// Function for Romeo's thoughts
void* romeo_thread(void* arg) {
    Story* story = (Story*)arg;

    while (story->scene < 5) {
        pthread_mutex_lock(story->lock);
        
        if (story->scene == 0) {
            printf("Romeo: Oh, heavy lightness! I cannot believe my eyes!\n");
            story->scene++;
        } else if (story->scene == 1) {
            printf("Romeo: I must declare my love for her!\n");
            story->scene++;
        } else if (story->scene == 2) {
            printf("Romeo: What fate awaits us, dear Juliet?\n");
            story->scene++;
        }

        pthread_mutex_unlock(story->lock);
        usleep(500000); // Sleep for 0.5 seconds
    }
    return NULL;
}

// Function for Juliet's thoughts
void* juliet_thread(void* arg) {
    Story* story = (Story*)arg;

    while (story->scene < 5) {
        pthread_mutex_lock(story->lock);
        
        if (story->scene == 0) {
            printf("Juliet: Romeo! Wherefore art thou, Romeo?\n");
            story->scene++;
        } else if (story->scene == 1) {
            printf("Juliet: My love is my strength and my weakness.\n");
            story->scene++;
        } else if (story->scene == 2) {
            printf("Juliet: The stars shine brighter with your love, Romeo.\n");
            story->scene++;
        }

        pthread_mutex_unlock(story->lock);
        usleep(500000); // Sleep for 0.5 seconds
    }
    return NULL;
}

// Function for Fate determining their tragic end
void* fate_thread(void* arg) {
    Story* story = (Story*)arg;

    while (story->scene < 5) {
        pthread_mutex_lock(story->lock);
        
        if (story->scene == 2) {
            printf("Fate: Alas, tragic ends await these lovers.\n");
            story->scene++;
        } else if (story->scene == 3) {
            printf("Fate: Miscommunication shall lead to despair!\n");
            story->scene++;
        } else if (story->scene == 4) {
            printf("Fate: Two households, alike in dignity, shall suffer!\n");
        }

        pthread_mutex_unlock(story->lock);
        usleep(500000); // Sleep for 0.5 seconds
    }
    
    // At the end, the tragic conclusion takes place
    printf("Fate: And thus, fate entwines the tragic lovers.\n");
    return NULL;
}