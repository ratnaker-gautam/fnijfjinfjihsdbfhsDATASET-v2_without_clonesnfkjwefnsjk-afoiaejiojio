//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: grateful
#include <stdio.h>

// A humble function to express gratitude for integers
void thank_int(int n) {
    if (n == 0) {
        printf("Thank you for the void of numbers!\n");
    } else if (n < 0) {
        printf("Thank you for the negative number, %d!\n", n);
    } else {
        printf("Thank you for the positive number, %d!\n", n);
        thank_int(n - 1); // Recursively thank the smaller number
    }
}

// A gracious function to express gratitude for arrays
void thank_array(int* arr, int size) {
    if (size == 0) {
        printf("Thank you for the empty array!\n");
    } else {
        printf("Thank you for the array of %d elements!\n", size);
        for (int i = 0; i < size; i++) {
            printf("    Thank you for element %d: %d\n", i, arr[i]);
        }
        thank_array(arr + 1, size - 1); // Recursively thank the smaller array
    }
}

// A courteous function to express gratitude for strings
void thank_string(char* str) {
    if (strlen(str) == 0) {
        printf("Thank you for the silent string!\n");
    } else {
        printf("Thank you for the string, \"%s\"!\n", str);
        thank_string(str + 1); // Recursively thank the smaller string
    }
}

int main() {
    // Express gratitude for integers
    thank_int(10);
    printf("\n");

    // Express gratitude for arrays
    int arr[] = {1, 2, 3, 4, 5};
    thank_array(arr, 5);
    printf("\n");

    // Express gratitude for strings
    char* str = "Thank you for this wonderful world!";
    thank_string(str);
    printf("\n");

    return 0;
}