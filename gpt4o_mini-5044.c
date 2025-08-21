//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define NUM_BAKERS 3
#define NUM_BREADS 5
#define NUM_DONUTS 7
#define NUM_CAKES 4

typedef struct {
    int *count;
    char name[20];
} Baker;

void *bake_goods(void *arg) {
    Baker *baker = (Baker *)arg;
    int items_baked = 0;

    for (int i = 0; i < baker->count[0]; i++) {
        // Simulate baking time
        sleep(1);
        items_baked++;
        printf("%s baked one item!\n", baker->name);
    }

    printf("%s finished baking. Total items baked: %d\n", baker->name, items_baked);
    return NULL;
}

int main() {
    pthread_t bakers[NUM_BAKERS];
    Baker baker_info[NUM_BAKERS];
    int item_counts[NUM_BAKERS][1] = { {NUM_BREADS}, {NUM_DONUTS}, {NUM_CAKES} };

    const char *baker_names[NUM_BAKERS] = { "Baker A", "Baker B", "Baker C" };

    for (int i = 0; i < NUM_BAKERS; i++) {
        baker_info[i].count = item_counts[i];
        strncpy(baker_info[i].name, baker_names[i], sizeof(baker_info[i].name));
        
        // Create the bakery thread for each baker
        if (pthread_create(&bakers[i], NULL, bake_goods, &baker_info[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Join the threads
    for (int i = 0; i < NUM_BAKERS; i++) {
        if (pthread_join(bakers[i], NULL) != 0) {
            perror("Failed to join thread");
            return 1;
        }
    }

    printf("All bakers finished their work for the day! \n");
    return 0;
}