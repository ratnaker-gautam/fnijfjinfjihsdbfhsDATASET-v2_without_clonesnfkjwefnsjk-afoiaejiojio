//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BUCKET_SIZE 10 // The amount of buckets in our tiny sorting kingdom

// Function to create a new bucket and return a pointer (or a magic wand!)
int* create_bucket(int size) {
    int* bucket = (int*)malloc(size * sizeof(int));
    if (!bucket) {
        printf("🪄 Oops! The bucket factory went bankrupt! Can't create more buckets!\n");
        exit(1);
    }
    return bucket;
}

// Function to perform a silly little insertion sort on the bucket
void insertion_sort(int* bucket, int size) {
    for (int i = 1; i < size; i++) {
        int key = bucket[i];
        int j = i - 1;
        // Let's move things around in a dance
        while (j >= 0 && bucket[j] > key) {
            bucket[j + 1] = bucket[j];
            j--;
        }
        bucket[j + 1] = key;
    }
}

// The whimsical bucket sort function
void bucket_sort(int* arr, int n) {
    if (n <= 0) {
        printf("⛔ Uh-oh! No numbers to sort! What are you waiting for?!\n");
        return;
    }

    // Create an array of buckets
    int** buckets = (int**)malloc(BUCKET_SIZE * sizeof(int*));
    int* bucket_sizes = (int*)calloc(BUCKET_SIZE, sizeof(int)); // Track each bucket's 'fullness'
    for (int i = 0; i < BUCKET_SIZE; ++i) {
        buckets[i] = create_bucket(n); // Create each bucket, like a proud parent!
    }

    // Distribute the numbers into their respective buckets
    for (int i = 0; i < n; i++) {
        int bucket_index = arr[i] / BUCKET_SIZE; // Find which bucket is responsible for the number
        bucket_index = bucket_index < BUCKET_SIZE ? bucket_index : BUCKET_SIZE - 1; // Limit our buckets to the size
        buckets[bucket_index][bucket_sizes[bucket_index]++] = arr[i]; // Place the number in the bucket with love
    }

    // Perform insertion sort in each bucket
    for (int i = 0; i < BUCKET_SIZE; i++) {
        insertion_sort(buckets[i], bucket_sizes[i]);
    }

    // Now the moment we've all been waiting for: merging our sorted buckets!
    int index = 0;
    for (int i = 0; i < BUCKET_SIZE; i++) {
        for (int j = 0; j < bucket_sizes[i]; j++) {
            arr[index++] = buckets[i][j]; // Finally, everyone into the main array!
        }
    }

    // Free the buckets (don’t let them feel too empty!)
    for (int i = 0; i < BUCKET_SIZE; ++i) {
        free(buckets[i]);
    }
    free(buckets);
    free(bucket_sizes);

    printf("🎉 Hooray! The numbers have been sorted! 🎉\n");
}

// Main function to tickle our bucket sorter
int main() {
    int arr[] = {42, 23, 4, 16, 8, 15, 23, 42, 8, 15}; // Our famous gang of grumpy numbers
    int n = sizeof(arr) / sizeof(arr[0]); // Calculate their size in the world of numbers

    printf("📦 Original numbers: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]); // Show off the original lineup!
    }
    printf("\n");

    // Let's sort 'em up!
    bucket_sort(arr, n);

    printf("🔮 Sorted numbers: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]); // Ta-da! The sorted lineup!
    }
    printf("\n");

    return 0; // Exit the sorting parade!
}