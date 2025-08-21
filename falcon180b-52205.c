//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate random numbers within a range
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print an array
void print_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to perform bucket sort
void bucket_sort(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    int bucket_size = max / n;
    int *buckets[n];

    for (int i = 0; i < n; i++) {
        buckets[i] = malloc(bucket_size * sizeof(int));
    }

    for (int i = 0; i < n; i++) {
        int j = 0;
        while (j < bucket_size) {
            if (arr[i] % (bucket_size * i) == j) {
                buckets[j][i] = arr[i];
                break;
            }
            j++;
        }
    }

    int k = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < bucket_size; j++) {
            if (buckets[j][i]!= 0) {
                arr[k] = buckets[j][i];
                k++;
            }
        }
    }
}

// Function to generate an array of random numbers
void generate_array(int arr[], int n, int min, int max) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand_range(min, max);
    }
}

int main() {
    srand(time(NULL));

    int n = 10;
    int min = 1;
    int max = 100;

    int arr[n];
    generate_array(arr, n, min, max);

    print_array(arr, n);

    bucket_sort(arr, n);

    printf("Sorted array: ");
    print_array(arr, n);

    return 0;
}