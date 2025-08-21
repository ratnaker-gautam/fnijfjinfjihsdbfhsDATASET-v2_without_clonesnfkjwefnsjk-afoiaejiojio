//Falcon2-11B DATASET v1.0 Category: Threading Library Implementation ; Style: genius
#include <stdio.h>
#include <pthread.h>

// Global variable
int shared_int = 0;

// Function to initialize the shared variable
void initialize_shared_var(void) {
    shared_int = 0;
}

// Function to increment the shared variable
void increment_shared_var(void) {
    shared_int++;
}

// Function to decrement the shared variable
void decrement_shared_var(void) {
    shared_int--;
}

// Function to print the value of the shared variable
void print_shared_var(void) {
    printf("Shared variable value: %d\n", shared_int);
}

// Function to check if the shared variable is even
int is_shared_var_even(void) {
    if (shared_int % 2 == 0) {
        return 1;
    } else {
        return 0;
    }
}

// Function to check if the shared variable is odd
int is_shared_var_odd(void) {
    if (shared_int % 2!= 0) {
        return 1;
    } else {
        return 0;
    }
}

// Function to create a new thread
void *create_thread(void *args) {
    // Unpack the argument
    int *incr = (int*)args;

    // Increment the shared variable
    for (int i = 0; i < *incr; i++) {
        increment_shared_var();
    }

    // Return a success status
    return NULL;
}

// Function to create a new thread
void *decrement_thread(void *args) {
    // Unpack the argument
    int *decr = (int*)args;

    // Decrement the shared variable
    for (int i = 0; i < *decr; i++) {
        decrement_shared_var();
    }

    // Return a success status
    return NULL;
}

// Function to create a new thread
void *check_even_thread(void *args) {
    // Unpack the argument
    int *is_even = (int*)args;

    // Check if the shared variable is even
    for (int i = 0; i < *is_even; i++) {
        if (is_shared_var_even()) {
            // Print the result
            printf("Shared variable is even!\n");
        } else {
            // Print the result
            printf("Shared variable is odd!\n");
        }
    }

    // Return a success status
    return NULL;
}

// Function to create a new thread
void *check_odd_thread(void *args) {
    // Unpack the argument
    int *is_odd = (int*)args;

    // Check if the shared variable is odd
    for (int i = 0; i < *is_odd; i++) {
        if (is_shared_var_odd()) {
            // Print the result
            printf("Shared variable is even!\n");
        } else {
            // Print the result
            printf("Shared variable is odd!\n");
        }
    }

    // Return a success status
    return NULL;
}

// Function to print usage information
void print_usage(void) {
    printf("Usage: <command> <arguments>\n");
    printf("Commands:\n");
    printf("  create <count> : Create <count> threads incrementing the shared variable\n");
    printf("  decrement <count> : Create <count> threads decrementing the shared variable\n");
    printf("  even <count> : Create <count> threads checking if the shared variable is even\n");
    printf("  odd <count> : Create <count> threads checking if the shared variable is odd\n");
    printf("Arguments:\n");
    printf("  <count> : Number of threads to create\n");
    printf("Example:\n");
    printf("  create 10\n");
    printf("  decrement 20\n");
    printf("  even 30\n");
    printf("  odd 40\n");
    printf("  quit\n");
}

// Function to create threads
void *create_threads(void *args) {
    // Unpack the argument
    int *count = (int*)args;

    // Create threads
    pthread_t threads[100];
    for (int i = 0; i < *count; i++) {
        pthread_create(&threads[i], NULL, create_thread, (void*)&count);
    }

    // Wait for all threads to finish
    for (int i = 0; i < *count; i++) {
        pthread_join(threads[i], NULL);
    }

    // Return a success status
    return NULL;
}

// Function to decrement the shared variable
void *decrement_threads(void *args) {
    // Unpack the argument
    int *count = (int*)args;

    // Create threads
    pthread_t threads[100];
    for (int i = 0; i < *count; i++) {
        pthread_create(&threads[i], NULL, decrement_thread, (void*)&count);
    }

    // Wait for all threads to finish
    for (int i = 0; i < *count; i++) {
        pthread_join(threads[i], NULL);
    }

    // Return a success status
    return NULL;
}

// Function to check if the shared variable is even
void *check_even_threads(void *args) {
    // Unpack the argument
    int *count = (int*)args;

    // Create threads
    pthread_t threads[100];
    for (int i = 0; i < *count; i++) {
        pthread_create(&threads[i], NULL, check_even_thread, (void*)&count);
    }

    // Wait for all threads to finish
    for (int i = 0; i < *count; i++) {
        pthread_join(threads[i], NULL);
    }

    // Return a success status
    return NULL;
}

// Function to check if the shared variable is odd
void *check_odd_threads(void *args) {
    // Unpack the argument
    int *count = (int*)args;

    // Create threads
    pthread_t threads[100];
    for (int i = 0; i < *count; i++) {
        pthread_create(&threads[i], NULL, check_odd_thread, (void*)&count);
    }

    // Wait for all threads to finish
    for (int i = 0; i < *count; i++) {
        pthread_join(threads[i], NULL);
    }

    // Return a success status
    return NULL;
}

// Main function
int main(int argc, char *argv[]) {
    // Initialize the shared variable
    initialize_shared_var();

    // Print the initial value of the shared variable
    print_shared_var();

    // Create threads
    pthread_t threads[100];
    pthread_create(&threads[0], NULL, create_threads, (void*)&argc);

    // Wait for all threads to finish
    for (int i = 0; i < argc; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the final value of the shared variable
    print_shared_var();

    // Clean up
    return 0;
}