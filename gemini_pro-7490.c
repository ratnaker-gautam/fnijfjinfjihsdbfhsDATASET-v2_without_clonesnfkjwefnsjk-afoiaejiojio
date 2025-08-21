//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: paranoid
#pragma GCC optimize ("O3")
#pragma GCC target("avx2,bmi2,lzcnt")
#pragma GCC push_options
#pragma GCC optimize ("unroll-loops")

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_RAND 100000000

// Declare a global array to store the random numbers
int rand_nums[MAX_SIZE];

// Function to generate and populate the global array with random numbers
void generate_rand_nums() {
    // Seed the random number generator with the current time
    srand(time(NULL));

    // Generate random numbers and store them in the array
    for (int i = 0; i < MAX_SIZE; i++) {
        rand_nums[i] = rand() % MAX_RAND;
    }
}

// Function to test the performance of the system call
void system_call_test() {
    // Get the current time
    time_t start_time = time(NULL);

    // Perform the system call to generate a list of files in the current directory
    system("ls -l");

    // Get the current time again
    time_t end_time = time(NULL);

    // Calculate the time taken by the system call
    double time_taken = difftime(end_time, start_time);

    // Print the time taken
    printf("Time taken by the system call: %f seconds\n", time_taken);
}

// Main function
int main() {
    // Generate the random numbers
    generate_rand_nums();

    // Test the performance of the system call
    system_call_test();

    return 0;
}