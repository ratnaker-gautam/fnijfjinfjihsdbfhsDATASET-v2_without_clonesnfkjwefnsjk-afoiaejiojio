//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 1000

// function to generate random number between min and max
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// function to calculate the sum of all elements in an array
int sum_array(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

// function to calculate the average of all elements in an array
double avg_array(int arr[], int size) {
    int sum = sum_array(arr, size);
    return (double) sum / size;
}

// function to calculate the standard deviation of an array
double std_dev(int arr[], int size) {
    int sum = 0;
    int mean = avg_array(arr, size);
    for (int i = 0; i < size; i++) {
        sum += pow((arr[i] - mean), 2);
    }
    return sqrt(sum / size);
}

int main() {
    srand(time(NULL));

    // create an array of random numbers
    int arr[MAX_NUM];
    for (int i = 0; i < MAX_NUM; i++) {
        arr[i] = rand_num(1, 100);
    }

    // calculate the sum, average, and standard deviation of the array
    int sum = sum_array(arr, MAX_NUM);
    double avg = avg_array(arr, MAX_NUM);
    double std_deviation = std_dev(arr, MAX_NUM);

    // print the results
    printf("The sum of all elements in the array is: %d\n", sum);
    printf("The average of all elements in the array is: %.2f\n", avg);
    printf("The standard deviation of the array is: %.2f\n", std_deviation);

    return 0;
}