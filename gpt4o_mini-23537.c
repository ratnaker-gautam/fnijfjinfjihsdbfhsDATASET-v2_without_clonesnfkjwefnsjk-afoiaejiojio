//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define SIZE 100
#define NUM_PLAYERS 4

typedef struct {
    int *array;
    int start;
    int end;
    int player_id;
} PlayerData;

void* player_sort(void* arg) {
    PlayerData *data = (PlayerData*)arg;
    int *array = data->array;
    int start = data->start;
    int end = data->end;

    printf("Player %d is sorting from index %d to %d.\n", data->player_id, start, end);
    
    // Simple bubble sort implementation
    for (int i = start; i < end; i++) {
        for (int j = start; j < end - i + start - 1; j++) {
            if (array[j] > array[j + 1]) {
                // Swap
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }

    printf("Player %d has finished sorting indices %d to %d.\n", data->player_id, start, end);
    return NULL;
}

void merge(int *array, int start, int mid, int end) {
    int i = start;
    int j = mid + 1;
    int k = 0;
    
    int *temp = (int*)malloc((end - start + 1) * sizeof(int));

    while (i <= mid && j <= end) {
        if (array[i] <= array[j]) {
            temp[k++] = array[i++];
        } else {
            temp[k++] = array[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = array[i++];
    }

    while (j <= end) {
        temp[k++] = array[j++];
    }

    for (i = start, k = 0; i <= end; i++, k++) {
        array[i] = temp[k];
    }

    free(temp);
}

void merge_sort(int *array, int start, int end) {
    if (start < end) {
        int mid = (start + end) / 2;
        merge_sort(array, start, mid);
        merge_sort(array, mid + 1, end);
        merge(array, start, mid, end);
    }
}

int main() {
    srand(time(NULL));
    int array[SIZE];
    pthread_t players[NUM_PLAYERS];
    PlayerData player_data[NUM_PLAYERS];

    // Fill array with random integers
    printf("Original array: ");
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 1000; // Random integers between 0 and 999
        printf("%d ", array[i]);
    }
    printf("\n");

    // Divide the array for each player
    int part_size = SIZE / NUM_PLAYERS;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        player_data[i].array = array;
        player_data[i].start = i * part_size;
        player_data[i].end = (i + 1) * part_size - 1;
        player_data[i].player_id = i + 1;
        if (i == NUM_PLAYERS - 1) {
            player_data[i].end = SIZE - 1; // Handle any remaining elements for the last player
        }
        pthread_create(&players[i], NULL, player_sort, (void*)&player_data[i]);
    }

    // Wait for all players to finish
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(players[i], NULL);
    }

    // Merge sorted subarrays into final sorted array
    for (int i = 1; i < NUM_PLAYERS; i++) {
        merge(array, 0, (i - 1) * part_size + (SIZE % NUM_PLAYERS), i * part_size - 1);
    }

    // Display the final sorted array
    printf("Sorted array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}