//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 100
#define BUCKET_COUNT 26 // Assuming only lowercase letters a-z for simplicity

// Define a struct for each string
typedef struct Bucket {
    char **strings;
    int count;
} Bucket;

// Function prototypes
void bucketSort(char **array, int n);
void insertIntoBucket(Bucket *bucket, char *string);
void printSortedStrings(Bucket *buckets);
void freeBuckets(Bucket *buckets);

int main() {
    // Example list of names (real-world scenario: sorting names)
    char *names[] = {
        "alice", "charlie", "bob", "david", "eve", 
        "frank", "grace", "helen", "ian", "jack", 
        "kara", "luke", "mona", "nina", "oliver"
    };
    int n = sizeof(names) / sizeof(names[0]);

    printf("Original names:\n");
    for (int i = 0; i < n; i++) {
        printf("%s ", names[i]);
    }
    printf("\n\n");

    bucketSort(names, n);

    printf("Sorted names:\n");
    for (int i = 0; i < n; i++) {
        printf("%s ", names[i]);
    }
    printf("\n");

    return 0;
}

// The main bucket sort function
void bucketSort(char **array, int n) {
    Bucket buckets[BUCKET_COUNT];
    // Initialize buckets
    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i].strings = malloc(n * sizeof(char *)); // allocate space for strings
        buckets[i].count = 0;
    }

    // Distribute strings into buckets based on their leading character
    for (int i = 0; i < n; i++) {
        // Assuming all strings will start with a lowercase letter
        int index = array[i][0] - 'a'; // Calculate index (0 for 'a', 1 for 'b', ..., 25 for 'z')
        insertIntoBucket(&buckets[index], array[i]);
    }

    // Print and free buckets
    printSortedStrings(buckets);
    freeBuckets(buckets);
}

// Helper function to insert a string into a bucket
void insertIntoBucket(Bucket *bucket, char *string) {
    bucket->strings[bucket->count] = (char *)malloc((strlen(string) + 1) * sizeof(char));
    strcpy(bucket->strings[bucket->count], string);
    bucket->count++;
}

// Function to print out the strings from the buckets in sorted order
void printSortedStrings(Bucket *buckets) {
    for (int i = 0; i < BUCKET_COUNT; i++) {
        if (buckets[i].count > 0) {
            // Sort strings in each bucket using simple insertion sort
            for (int j = 1; j < buckets[i].count; j++) {
                char *key = buckets[i].strings[j];
                int k = j - 1;
                while (k >= 0 && strcmp(buckets[i].strings[k], key) > 0) {
                    buckets[i].strings[k + 1] = buckets[i].strings[k];
                    k--;
                }
                buckets[i].strings[k + 1] = key;
            }

            // Print the sorted bucket
            for (int j = 0; j < buckets[i].count; j++) {
                printf("%s ", buckets[i].strings[j]);
            }
        }
    }
    printf("\n");
}

// Free the allocated memory for buckets
void freeBuckets(Bucket *buckets) {
    for (int i = 0; i < BUCKET_COUNT; i++) {
        for (int j = 0; j < buckets[i].count; j++) {
            free(buckets[i].strings[j]); // Free each string
        }
        free(buckets[i].strings); // Free the array of strings
    }
}