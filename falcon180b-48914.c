//Falcon-180B DATASET v1.0 Category: Data mining ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate mean
double calculate_mean(int arr[], int n) {
    int sum = 0;
    for(int i=0; i<n; i++) {
        sum += arr[i];
    }
    return (double)sum/n;
}

// Function to calculate median
double calculate_median(int arr[], int n) {
    int mid = n/2;
    if(n%2 == 0) {
        return (arr[mid-1] + arr[mid])/2.0;
    } else {
        return arr[mid];
    }
}

// Function to calculate mode
int calculate_mode(int arr[], int n) {
    int max_count = 0;
    int mode = arr[0];
    for(int i=0; i<n; i++) {
        int count = 1;
        for(int j=i+1; j<n; j++) {
            if(arr[i] == arr[j]) {
                count++;
            }
        }
        if(count > max_count) {
            max_count = count;
            mode = arr[i];
        }
    }
    return mode;
}

// Function to calculate standard deviation
double calculate_std_dev(int arr[], int n) {
    double mean = calculate_mean(arr, n);
    double sum = 0;
    for(int i=0; i<n; i++) {
        sum += pow((arr[i]-mean), 2);
    }
    return sqrt(sum/n);
}

// Function to perform data mining
void data_mining(int arr[], int n) {
    printf("Mean: %.2f\n", calculate_mean(arr, n));
    printf("Median: %.2f\n", calculate_median(arr, n));
    printf("Mode: %d\n", calculate_mode(arr, n));
    printf("Standard Deviation: %.2f\n", calculate_std_dev(arr, n));
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int n = sizeof(arr)/sizeof(arr[0]);
    data_mining(arr, n);
    return 0;
}