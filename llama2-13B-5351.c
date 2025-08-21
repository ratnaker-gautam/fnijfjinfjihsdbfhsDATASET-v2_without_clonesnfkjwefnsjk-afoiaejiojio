//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LEN 1024

// Function to reverse a string
void reverse_string(char *str) {
    int i, j, temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to permute a string
void permute_string(char *str) {
    int i, j, k;
    for (i = 0; i < strlen(str); i++) {
        for (j = i + 1; j < strlen(str); j++) {
            char temp = str[i];
            str[i] = str[j];
            str[j] = temp;
        }
    }
}

// Function to rotate a string
void rotate_string(char *str, int n) {
    int i, j, k;
    for (i = 0; i < n / 2; i++) {
        for (j = 0; j < strlen(str); j++) {
            char temp = str[j];
            k = (j + n) % strlen(str);
            str[j] = str[k];
            str[k] = temp;
        }
    }
}

int main() {
    char str[MAX_LEN] = "scientific";

    // Reverse the string
    reverse_string(str);
    printf("Reversed string: %s\n", str);

    // Permute the string
    permute_string(str);
    printf("Permuted string: %s\n", str);

    // Rotate the string by 3 positions
    rotate_string(str, 3);
    printf("Rotated string: %s\n", str);

    return 0;
}