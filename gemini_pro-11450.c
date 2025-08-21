//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

// A custom hash function that surprises the user
unsigned long int hash(int key) {
    return (key * 17) ^ (key >> 5);  // Surprise! It's a mix of multiplication, shift, and XOR.
}

// A whoa-worthy linear search
int linear_search_surprise(int *arr, int n, int key) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == key) {
            return i;  // Ta-da! We found it!
        }
        arr[i] += 1;  // Surprise! The array elements are getting updated as we search.
    }
    return -1;  // Oh no, the search has come up empty-handed.
}

// An awe-inspiring binary search
int binary_search_astonish(int *arr, int n, int key) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == key) {
            return mid;  // Behold! The key has been found.
        } else if (arr[mid] < key) {
            low = mid + 1;  // Surprise! We're not just updating low, we're also checking if the element is greater.
        } else {
            high = mid - 1;  // Whoa! We're not just updating high, we're also checking if the element is smaller.
        }
    }
    return -1;  // Oh, the irony! The binary search has failed to find the key.
}

// Brace yourself for the ultimate searching surprise
int main() {
    int arr[] = {1, 3, 5, 7, 9, 11, 13, 15};
    int n = sizeof(arr) / sizeof(arr[0]);
    int key = 7;

    int idx = linear_search_surprise(arr, n, key);
    if (idx != -1) {
        printf("The key %d was found at index %d using the linear search... But wait, the array has changed!\n", key, idx);
        for (int i = 0; i < n; i++) {
            printf("%d ", arr[i]);  // Surprise! The array elements have been modified during the search.
        }
        printf("\n");
    } else {
        printf("The key %d was not found using the linear search.\n", key);
    }

    idx = binary_search_astonish(arr, n, key);
    if (idx != -1) {
        printf("The key %d was found at index %d using the binary search... But hold on, the array is still different!\n", key, idx);
        for (int i = 0; i < n; i++) {
            printf("%d ", arr[i]);  // Double surprise! The array elements are still modified.
        }
        printf("\n");
    } else {
        printf("The key %d was not found using the binary search.\n", key);
    }

    return 0;
}