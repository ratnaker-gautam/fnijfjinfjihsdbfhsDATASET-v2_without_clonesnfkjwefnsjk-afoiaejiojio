//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

// Function to calculate the mean of an array
double calculate_mean(int arr[], int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return (double) sum / n;
}

// Function to calculate the median of an array
double calculate_median(int arr[], int n) {
    int middle = n / 2;
    int sum = 0;
    if (n % 2 == 0) {
        for (int i = middle - 1; i >= 0; i--) {
            sum += arr[i];
        }
        for (int i = middle; i < n; i++) {
            sum += arr[i];
        }
        return (double) sum / n;
    } else {
        for (int i = middle - 1; i >= 0; i--) {
            sum += arr[i];
        }
        return (double) (arr[middle] + sum) / n;
    }
}

// Function to calculate the mode of an array
int calculate_mode(int arr[], int n) {
    int max_count = 0;
    int mode = 0;
    int count = 0;
    for (int i = 0; i < n; i++) {
        count = 0;
        for (int j = 0; j < n; j++) {
            if (arr[i] == arr[j]) {
                count++;
            }
        }
        if (count > max_count) {
            max_count = count;
            mode = arr[i];
        }
    }
    return mode;
}

// Function to calculate the standard deviation of an array
double calculate_std_dev(int arr[], int n) {
    double mean = calculate_mean(arr, n);
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += pow((arr[i] - mean), 2);
    }
    return sqrt(sum / n);
}

// Function to print the statistics of an array
void print_stats(int arr[], int n) {
    double mean = calculate_mean(arr, n);
    double median = calculate_median(arr, n);
    int mode = calculate_mode(arr, n);
    double std_dev = calculate_std_dev(arr, n);

    printf("Mean: %.2f\n", mean);
    printf("Median: %d\n", median);
    printf("Mode: %d\n", mode);
    printf("Standard Deviation: %.2f\n", std_dev);
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int n = sizeof(arr) / sizeof(arr[0]);

    print_stats(arr, n);

    return 0;
}