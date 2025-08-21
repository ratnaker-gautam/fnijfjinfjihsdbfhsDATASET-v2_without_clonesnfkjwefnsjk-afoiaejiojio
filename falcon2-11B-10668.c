//Falcon2-11B DATASET v1.0 Category: Arithmetic ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

// Global variables
int num1, num2;

// Thread function
void *add(void *arg) {
    int *result = (int *) arg;
    int sum = num1 + num2;
    *result = sum;
    pthread_exit(NULL);
}

void *subtract(void *arg) {
    int *result = (int *) arg;
    int difference = num1 - num2;
    *result = difference;
    pthread_exit(NULL);
}

void *multiply(void *arg) {
    int *result = (int *) arg;
    int product = num1 * num2;
    *result = product;
    pthread_exit(NULL);
}

void *divide(void *arg) {
    int *result = (int *) arg;
    if (num2 == 0) {
        fprintf(stderr, "Error: Division by zero!\n");
        pthread_exit(NULL);
    }
    int quotient = num1 / num2;
    *result = quotient;
    pthread_exit(NULL);
}

int main() {
    // Create three threads
    pthread_t add_thread, subtract_thread, multiply_thread, divide_thread;
    
    // Create four integer variables
    int add_result, subtract_result, multiply_result, divide_result;
    
    // Initialize num1 and num2
    num1 = 10;
    num2 = 5;
    
    // Start the threads
    pthread_create(&add_thread, NULL, add, &add_result);
    pthread_create(&subtract_thread, NULL, subtract, &subtract_result);
    pthread_create(&multiply_thread, NULL, multiply, &multiply_result);
    pthread_create(&divide_thread, NULL, divide, &divide_result);
    
    // Wait for all threads to finish
    pthread_join(add_thread, NULL);
    pthread_join(subtract_thread, NULL);
    pthread_join(multiply_thread, NULL);
    pthread_join(divide_thread, NULL);
    
    // Print the results
    printf("Addition: %d\n", add_result);
    printf("Subtraction: %d\n", subtract_result);
    printf("Multiplication: %d\n", multiply_result);
    printf("Division: %d\n", divide_result);
    
    // Exit the program
    return 0;
}