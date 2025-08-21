//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1000

typedef struct {
    int data;
    int count;
} BucketElement;

void happy_print(char *message) {
    printf("%s\n", message);
    for (int i = 0; i < strlen(message); i++) {
        putchar((isalpha(message[i]) ? toupper(message[i]) : message[i]));
    }
    printf(" :D\n");
}

void happy_bucket_sort(int arr[], int n) {
    int i;
    int size = (int)ceil(n * 1.0 * sizeof(int) / sizeof(BucketElement));
    BucketElement *bucket = (BucketElement *)calloc(size, sizeof(BucketElement));

    if (!bucket) {
        happy_print("Allocation failed. :(\n");
        return;
    }

    for (i = 0; i < n; i++) {
        int index = lroundf(arr[i] * 1.0 * (size - 1) / MAX_SIZE);
        bucket[index].data = arr[i];
        bucket[index].count++;
    }

    for (i = 0; i < size; i++) {
        if (bucket[i].count > 0) {
            for (int j = 0; j < bucket[i].count; j++) {
                int index = i * (n / size) + j / bucket[i].count;
                arr[index] = bucket[i].data;
            }
        }
    }

    free(bucket);
    happy_print("Sorting done! :D\n");
}

int main() {
    int arr[MAX_SIZE], n;

    srand(time(NULL));

    happy_print("Enter array size: ");
    scanf("%d", &n);

    happy_print("Enter elements:");
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    happy_bucket_sort(arr, n);

    happy_print("Sorted array:");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}