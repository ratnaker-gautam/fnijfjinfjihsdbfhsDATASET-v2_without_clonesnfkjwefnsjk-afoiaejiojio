//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to perform bubble sort on an array
void bubble_sort(int arr[], int n) {
    for(int i = 0; i < n-1; i++) {
        for(int j = 0; j < n-i-1; j++) {
            if(arr[j] > arr[j+1]) {
                // Swap elements
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

// Function to calculate factorial
unsigned long long factorial(int n) {
    if(n == 0) return 1;
    return n * factorial(n - 1);
}

// Function to generate an array of random numbers
void generate_random_array(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        arr[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

// Function to print an array
void print_array(int arr[], int n) {
    printf("Array: ");
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    // Magical welcome message! 🌟
    printf("✨ Welcome to the C Benchmarking Program! Let's measure some fun! ✨\n\n");
    
    int n = 1000; // Size of the array
    int arr[n];
    generate_random_array(arr, n);
    
    printf("A cheerful array of %d random numbers has been generated! 🎉\n", n);
    
    // Benchmarking sorting the array
    clock_t start_sort = clock();
    bubble_sort(arr, n);
    clock_t end_sort = clock();
    
    printf("Sorting the array took: %lf seconds.\n", (double)(end_sort - start_sort) / CLOCKS_PER_SEC);
    print_array(arr, n); // Print the sorted array
    
    // Benchmarking factorial calculation
    int factorial_num = 20; // Number to calculate factorial
    printf("Let’s calculate the factorial of %d! 🤓\n", factorial_num);
    
    clock_t start_factorial = clock();
    unsigned long long result = factorial(factorial_num);
    clock_t end_factorial = clock();
    
    printf("Calculating factorial(%d) = %llu took: %lf seconds.\n", factorial_num, result, (double)(end_factorial - start_factorial) / CLOCKS_PER_SEC);
    
    // Concluding message! 🌈
    printf("\n🎉 All tasks completed! Thank you for using the C Benchmarking Program! 🎈\n");
    return 0;
}