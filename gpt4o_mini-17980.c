//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_BAKERS 3
#define NUM_ITEMS 5

const char *items[NUM_ITEMS] = {
    "🥐 Croissant",
    "🍞 Bread",
    "🍩 Donut",
    "🍰 Cake",
    "🥧 Pie"
};

void *bake_item(void *arg) {
    int baker_id = *(int *)arg;
    int baking_time;

    for (int i = 0; i < NUM_ITEMS; i++) {
        // Random baking time between 1 to 5 seconds
        baking_time = rand() % 5 + 1;
        
        printf("Baker %d is baking %s for %d seconds...\n", baker_id + 1, items[i], baking_time);
        sleep(baking_time); // Simulate baking time
        
        printf("Yay! Baker %d has finished baking %s! 🎉\n", baker_id + 1, items[i]);
    }
    
    pthread_exit(NULL);
}

int main() {
    pthread_t bakers[NUM_BAKERS];
    int baker_ids[NUM_BAKERS];

    // Seed the random number generator
    srand(time(NULL));

    printf("🌟 Welcome to our Happy Bakery! 🌟\n");

    // Create threads for bakers
    for (int i = 0; i < NUM_BAKERS; i++) {
        baker_ids[i] = i;
        if (pthread_create(&bakers[i], NULL, bake_item, (void *)&baker_ids[i]) != 0) {
            printf("Error creating thread for Baker %d!\n", i + 1);
            return 1;
        }
    }

    // Wait for all bakers to finish
    for (int i = 0; i < NUM_BAKERS; i++) {
        pthread_join(bakers[i], NULL);
    }

    printf("🎈 All baking is done! Thank you for visiting our Happy Bakery! 🎈\n");
    return 0;
}