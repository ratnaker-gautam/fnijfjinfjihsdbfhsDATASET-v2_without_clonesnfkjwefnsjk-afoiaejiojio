//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

int main() {
    int a, b, c, d, e;
    int sum, diff, prod, quot, rem;
    int max, min, avg;
    int count = 0;
    int arr[100]; //array to store numbers

    //initializing the array with random numbers
    for(int i=0; i<100; i++) {
        arr[i] = rand()%100;
    }

    //finding the maximum and minimum numbers in the array
    for(int i=0; i<100; i++) {
        if(arr[i] > max) {
            max = arr[i];
        }
        if(arr[i] < min) {
            min = arr[i];
        }
    }

    //calculating the average of the array
    for(int i=0; i<100; i++) {
        sum += arr[i];
    }
    avg = sum/100;

    //performing arithmetic operations on the array
    for(int i=0; i<100; i++) {
        a = arr[i];
        b = arr[i+1];
        c = arr[i+2];
        d = arr[i+3];
        e = arr[i+4];

        //addition
        sum = a + b + c + d + e;

        //subtraction
        diff = a - b - c - d - e;

        //multiplication
        prod = a * b * c * d * e;

        //division
        if(prod!= 0) {
            quot = a / (b * c * d * e);
            rem = a % (b * c * d * e);
        } else {
            quot = 0;
            rem = 0;
        }

        //displaying the results
        printf("Sum: %d\n", sum);
        printf("Difference: %d\n", diff);
        printf("Product: %d\n", prod);
        printf("Quotient: %d\n", quot);
        printf("Remainder: %d\n", rem);
        printf("\n");
    }

    //finding the maximum and minimum numbers in the array
    for(int i=0; i<100; i++) {
        if(arr[i] > max) {
            max = arr[i];
        }
        if(arr[i] < min) {
            min = arr[i];
        }
    }

    //calculating the average of the array
    for(int i=0; i<100; i++) {
        sum += arr[i];
    }
    avg = sum/100;

    //displaying the results
    printf("Maximum: %d\n", max);
    printf("Minimum: %d\n", min);
    printf("Average: %d\n", avg);

    return 0;
}