//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

// Function to perform bitwise AND operation
void* bitwise_and(void* arg) {
    int* nums = (int*)arg;
    int result = nums[0] & nums[1];
    printf("Bitwise AND of %d and %d = %d\n", nums[0], nums[1], result);
    return NULL;
}

// Function to perform bitwise OR operation
void* bitwise_or(void* arg) {
    int* nums = (int*)arg;
    int result = nums[0] | nums[1];
    printf("Bitwise OR of %d and %d = %d\n", nums[0], nums[1], result);
    return NULL;
}

// Function to perform bitwise XOR operation
void* bitwise_xor(void* arg) {
    int* nums = (int*)arg;
    int result = nums[0] ^ nums[1];
    printf("Bitwise XOR of %d and %d = %d\n", nums[0], nums[1], result);
    return NULL;
}

// Function to perform bitwise NOT operation
void* bitwise_not(void* arg) {
    int num = *(int*)arg;
    int result = ~num;
    printf("Bitwise NOT of %d = %d\n", num, result);
    return NULL;
}

// Function to perform left shift
void* left_shift(void* arg) {
    int* nums = (int*)arg;
    int result = nums[0] << nums[1];
    printf("%d left shifted by %d = %d\n", nums[0], nums[1], result);
    return NULL;
}

// Function to perform right shift
void* right_shift(void* arg) {
    int* nums = (int*)arg;
    int result = nums[0] >> nums[1];
    printf("%d right shifted by %d = %d\n", nums[0], nums[1], result);
    return NULL;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    pthread_t threads[6];
    int nums1[2], nums2[2], num;

    // Random numbers for AND, OR, XOR operations
    nums1[0] = rand() % 100;
    nums1[1] = rand() % 100;

    // Random numbers for left and right shift operations
    nums2[0] = rand() % 100;
    nums2[1] = rand() % 8; // Right/left shift by 0-7

    // Random number for NOT operation
    num = rand() % 100;

    // Create threads for each bitwise operation
    pthread_create(&threads[0], NULL, bitwise_and, (void*)nums1);
    pthread_create(&threads[1], NULL, bitwise_or, (void*)nums1);
    pthread_create(&threads[2], NULL, bitwise_xor, (void*)nums1);
    pthread_create(&threads[3], NULL, bitwise_not, (void*)&num);
    pthread_create(&threads[4], NULL, left_shift, (void*)nums2);
    pthread_create(&threads[5], NULL, right_shift, (void*)nums2);

    // Wait for all threads to finish
    for (int i = 0; i < 6; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}