//Falcon2-11B DATASET v1.0 Category: Dice Roller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

// Structure to hold the thread data
struct thread_data {
    int thread_id;
    int dice_rolls;
};

// Function to generate random numbers
void* generate_random_numbers(void* args) {
    struct thread_data* data = (struct thread_data*)args;
    int dice_rolls = data->dice_rolls;

    for (int i = 0; i < dice_rolls; i++) {
        srand(time(NULL));
        int random_num = rand() % 6 + 1;
        printf("Thread %d rolled a %d\n", data->thread_id, random_num);
    }

    return NULL;
}

// Function to calculate the sum of the dice rolls
int calculate_sum(int dice_rolls, int *dice_rolls_array) {
    int sum = 0;
    for (int i = 0; i < dice_rolls; i++) {
        sum += dice_rolls_array[i];
    }
    return sum;
}

// Main function
int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data thread_data[NUM_THREADS];
    int dice_rolls = 100;

    // Create thread data for each thread
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].dice_rolls = dice_rolls;
    }

    // Start the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, generate_random_numbers, &thread_data[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Calculate the sum of all dice rolls
    int dice_rolls_array[dice_rolls];
    for (int i = 0; i < NUM_THREADS; i++) {
        int *dice_rolls_array_ptr = dice_rolls_array + i * dice_rolls;
        int sum = calculate_sum(dice_rolls, dice_rolls_array_ptr);
        printf("Thread %d rolled a total of %d\n", i, sum);
    }

    return 0;
}