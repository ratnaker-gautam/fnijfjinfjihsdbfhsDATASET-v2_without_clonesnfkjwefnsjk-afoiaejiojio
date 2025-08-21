//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1000
#define MIN_VALUE -1000000
#define PI M_PI

typedef struct {
    int x, y;
} point;

void print_array(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

point add(point p1, point p2) {
    point result;
    result.x = p1.x + p2.x;
    result.y = p1.y + p2.y;
    return result;
}

int multiply(int num1, int num2) {
    return num1 * num2;
}

int subtract(int num1, int num2) {
    return num1 - num2;
}

int divide(int num1, int num2) {
    if (num2 == 0) {
        printf("Error: division by zero!\n");
        exit(EXIT_FAILURE);
    }
    return num1 / num2;
}

int main() {
    srand(time(NULL));
    int i, j, num1, num2, result;
    point p1, p2, p3;
    int arr1[MAX_SIZE], arr2[MAX_SIZE];

    printf("Randomly generated numbers:\n");
    num1 = rand() % 100 + 1;
    num2 = rand() % 100 + 1;
    printf("Num1: %d, Num2: %d\n", num1, num2);

    printf("Multiplication:\n");
    result = multiply(num1, num2);
    printf("Result: %d\n", result);

    printf("Addition of two points:\n");
    p1.x = rand() % 50 + 1;
    p1.y = rand() % 50 + 1;
    p2.x = rand() % 50 + 1;
    p2.y = rand() % 50 + 1;
    p3 = add(p1, p2);
    printf("Point1: (%d, %d)\n", p1.x, p1.y);
    printf("Point2: (%d, %d)\n", p2.x, p2.y);
    printf("Sum: (%d, %d)\n", p3.x, p3.y);

    printf("Subtraction of two integers:\n");
    num1 = rand() % 100 + 1;
    num2 = rand() % 100 + 1;
    result = subtract(num1, num2);
    printf("Num1: %d, Num2: %d\n", num1, num2);
    printf("Difference: %d\n", result);

    printf("Filling arrays with random integers:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        arr1[i] = rand() % 100 + 1;
        arr2[i] = rand() % 100 + 1;
    }

    printf("Array1:\n");
    print_array(arr1, MAX_SIZE);

    printf("Array2:\n");
    print_array(arr2, MAX_SIZE);

    printf("Multiplication of two arrays element-wise:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        result = multiply(arr1[i], arr2[i]);
        printf("Result[%d]: %d\n", i, result);
    }

    printf("Division of two integers:\n");
    num1 = rand() % 100 + 1;
    num2 = rand() % 100 + 1;
    result = divide(num1, num2);
    printf("Num1: %d, Num2: %d\n", num1, num2);
    printf("Quotient: %d\n", result);

    return 0;
}