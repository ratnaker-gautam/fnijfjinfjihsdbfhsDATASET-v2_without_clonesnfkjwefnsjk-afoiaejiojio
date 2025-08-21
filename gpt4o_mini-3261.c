//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define NUM_FORTUNES 10
#define MAX_LINE_LENGTH 200

// Structure to hold fortune data
typedef struct {
    char fortunes[NUM_FORTUNES][MAX_LINE_LENGTH];
    int count;
} FortuneTeller;

void* tell_fortune(void* arg) {
    FortuneTeller* ft = (FortuneTeller*)arg;
    
    // seed the random function
    srand(time(NULL) ^ pthread_self());

    // Randomly select a fortune
    int index = rand() % ft->count;
    
    printf("Your fortune is: %s\n", ft->fortunes[index]);
    
    // Simulate delay for dramatic effect
    sleep(rand() % 4 + 1);
    
    pthread_exit(NULL);
}

void initialize_fortunes(FortuneTeller* ft) {
    strcpy(ft->fortunes[0], "You will find joy in unexpected places.");
    strcpy(ft->fortunes[1], "A significant change is coming your way.");
    strcpy(ft->fortunes[2], "Do not be afraid to take the road less traveled.");
    strcpy(ft->fortunes[3], "Your kindness will lead to great rewards.");
    strcpy(ft->fortunes[4], "Adventure awaits you around the corner.");
    strcpy(ft->fortunes[5], "Someone close to you will surprise you.");
    strcpy(ft->fortunes[6], "Now is the time to pursue your goals.");
    strcpy(ft->fortunes[7], "You will reconnect with an old friend.");
    strcpy(ft->fortunes[8], "A mystery will soon be solved.");
    strcpy(ft->fortunes[9], "Your intuition is strong; trust it.");
    
    ft->count = NUM_FORTUNES;
}

int main() {
    pthread_t threads[3];
    FortuneTeller ft;  
    initialize_fortunes(&ft);

    printf("Welcome to the Asynchronous Fortune Teller!\n");
    
    // Create multiple threads to tell fortunes
    for (int i = 0; i < 3; i++) {
        if (pthread_create(&threads[i], NULL, tell_fortune, (void*)&ft) != 0) {
            fprintf(stderr, "Error creating thread\n");
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Thank you for visiting the Fortune Teller!\n");
    return 0;
}