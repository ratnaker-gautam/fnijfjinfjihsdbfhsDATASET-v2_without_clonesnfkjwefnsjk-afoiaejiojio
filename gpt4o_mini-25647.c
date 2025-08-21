//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define BUFFER_SIZE 256

// Structure to hold arguments for the thread
typedef struct {
    char input[BUFFER_SIZE];
    char output[BUFFER_SIZE];
} ThreadData;

// Function to convert a decimal number to binary
void* decimalToBinary(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int num = atoi(data->input);
    int index = 0;
    
    // If the number is zero, handle it specially
    if (num == 0) {
        strcpy(data->output, "0");
        return NULL;
    }

    // Convert decimal to binary
    while (num > 0) {
        data->output[index++] = (num % 2) + '0';  // Store the binary digit
        num /= 2;
    }
    data->output[index] = '\0';

    // Reverse the string as we constructed it backwards
    for (int i = 0; i < index / 2; i++) {
        char temp = data->output[i];
        data->output[i] = data->output[index - i - 1];
        data->output[index - i - 1] = temp;
    }

    return NULL;
}

// Function to get user input asynchronously
void* getInput(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    printf("Please enter a decimal number (Type '-1' to exit): ");
    
    while (1) {
        // Get user input
        fgets(data->input, BUFFER_SIZE, stdin);
        data->input[strcspn(data->input, "\n")] = 0; // Remove newline character

        if (strcmp(data->input, "-1") == 0) {
            printf("Exiting...\n");
            break;
        }

        // Create a new thread to process the input
        pthread_t thread;
        if (pthread_create(&thread, NULL, decimalToBinary, data) != 0) {
            fprintf(stderr, "Error creating thread\n");
            continue;
        }

        // Wait for the thread to finish
        pthread_join(thread, NULL);
        printf("Binary Representation of %s: %s\n", data->input, data->output);
    }
    return NULL; 
}

// Main function to start the program
int main() {
    pthread_t inputThread;
    ThreadData data;

    // Initialize output string
    memset(data.output, 0, sizeof(data.output));

    // Create a thread for asynchronous input
    if (pthread_create(&inputThread, NULL, getInput, &data) != 0) {
        fprintf(stderr, "Error creating input thread\n");
        return 1;
    }

    // Wait for the input thread to finish
    pthread_join(inputThread, NULL);

    return 0;
}