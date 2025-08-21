//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

#define MAX_STRING_LENGTH 100

// Function prototypes
int get_memory_usage(double *memory_usage);
void print_memory_usage(double memory_usage);
void init_random_string(char *string);

int main() {
    char string[MAX_STRING_LENGTH];
    double memory_usage;
    int i;

    // Initialize random string
    init_random_string(string);

    // Print initial memory usage
    printf("Initial memory usage:\n");
    get_memory_usage(&memory_usage);
    print_memory_usage(memory_usage);

    for (i = 0; i < 10; i++) {
        strcat(string, string); // Concatenate string to itself to increase memory usage
    }

    // Print memory usage after increasing
    printf("\nMemory usage after increasing:\n");
    get_memory_usage(&memory_usage);
    print_memory_usage(memory_usage);

    return 0;
}

// Function to get memory usage
int get_memory_usage(double *memory_usage) {
    struct rusage usage;
    int retval = getrusage(RUSAGE_SELF, &usage);
    if (retval == -1) {
        perror("getrusage");
        exit(EXIT_FAILURE);
    }
    *memory_usage = (double) usage.ru_maxrss / 1024.0; // Convert to KB
    return retval;
}

// Function to print memory usage
void print_memory_usage(double memory_usage) {
    printf("Current memory usage: %.2f KB\n", memory_usage);
}

// Function to initialize random string
void init_random_string(char *string) {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_STRING_LENGTH; i++) {
        string[i] = rand() % 26 + 'a'; // Random lowercase letter
    }
    string[MAX_STRING_LENGTH - 1] = '\0'; // Add null terminator
}