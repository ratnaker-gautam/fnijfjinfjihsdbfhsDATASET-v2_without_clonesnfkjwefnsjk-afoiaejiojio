//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_LENGTH 10

void swap(char *x, char *y) {
    char temp = *x;
    *x = *y;
    *y = temp;
}

// Function to check if a character is already encountered
bool isSafe(char *str, int start, int curr) {
    for (int i = start; i < curr; i++) {
        if (str[i] == str[curr]) {
            return false;
        }
    }
    return true;
}

void permute(char *str, int left, int right) {
    if (left == right) {
        printf("%s\n", str);
    } else {
        for (int i = left; i <= right; i++) {
            if (isSafe(str, left, i)) {
                swap((str + left), (str + i));
                permute(str, left + 1, right);
                swap((str + left), (str + i)); // backtrack
            }
        }
    }
}

int main() {
    char str[MAX_LENGTH + 1];
    
    printf("Enter a string (up to %d characters): ", MAX_LENGTH);
    fgets(str, sizeof(str), stdin);
    
    str[strcspn(str, "\n")] = 0;  // Remove newline character if present

    int len = strlen(str);
    
    if (len > MAX_LENGTH) {
        printf("Input string exceeds maximum length of %d.\n", MAX_LENGTH);
        return 1;
    }

    printf("Generating permutations for the string: \"%s\"\n", str);
    permute(str, 0, len - 1);
    
    return 0;
}