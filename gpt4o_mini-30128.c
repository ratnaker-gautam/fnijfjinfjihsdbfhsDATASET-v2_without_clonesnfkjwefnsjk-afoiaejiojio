//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define MAX_THREADS 5
#define BUFFER_SIZE 32

// Struct to pass parameters to the thread function
struct thread_data {
    int decimal;
    char binary[BUFFER_SIZE];
};

// Function to convert decimal to binary
void* decimal_to_binary(void* arg) {
    struct thread_data* data = (struct thread_data*)arg;
    int num = data->decimal;
    char* binary = data->binary;

    binary[BUFFER_SIZE - 1] = '\0';
    
    for (int i = BUFFER_SIZE - 2; i >= 0 && num > 0; --i) {
        binary[i] = (num % 2) ? '1' : '0';
        num /= 2;
    }

    // Remove leading zeros from the binary representation
    char* start = binary;
    while (*start == '0' && *(start + 1) != '\0') {
        start++;
    }
    strcpy(data->binary, start);

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[MAX_THREADS];
    struct thread_data thread_data_array[MAX_THREADS];
    int decimal_numbers[MAX_THREADS] = {10, 255, 16, 42, 73}; // Example numbers
    int rc;

    printf("Decimal to Binary Converter\n");
    printf("=============================\n");

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_data_array[i].decimal = decimal_numbers[i];
        rc = pthread_create(&threads[i], NULL, decimal_to_binary, (void*)&thread_data_array[i]);
        if (rc) {
            fprintf(stderr, "Error: unable to create thread %d, %d\n", i, rc);
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Decimal\tBinary\n");
    printf("==========================\n");
    for (int i = 0; i < MAX_THREADS; i++) {
        printf("%d\t%s\n", thread_data_array[i].decimal, thread_data_array[i].binary);
    }

    return 0;
}