//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Function to print a message to the console
void print_message(const char* message) {
    printf("%s\n", message);
}

// Function to calculate the factorial of a given number
int factorial(int n) {
    int result = 1;
    for (int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}

// Function to reverse a given string
char* reverse_string(char* str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
    return str;
}

// Function to sort an array of integers using bubble sort
void bubble_sort(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    print_message("Hello, World!");

    int n = 5;
    int fact = factorial(n);
    char str[20] = "Hello";
    char* reversed_str = reverse_string(str);

    int arr[5] = {5, 3, 1, 4, 2};
    bubble_sort(arr, 5);

    printf("Factorial of %d is %d\n", n, fact);
    printf("Reversed string is %s\n", reversed_str);
    for (int i = 0; i < 5; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}