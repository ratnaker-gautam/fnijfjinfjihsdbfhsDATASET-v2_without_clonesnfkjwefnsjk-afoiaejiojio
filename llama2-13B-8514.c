//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: authentic
#include <stdio.h>
#include <string.h>

#define MAX_STRLEN 20

int main() {
    char str1[] = "The quick brown fox jumps over the lazy dog";
    char str2[] = "The slow brown fox sleeps under the lazy cat";
    char str3[MAX_STRLEN];
    char temp[MAX_STRLEN];

    // Example 1: Swap two strings
    swap_strings(str1, str2);
    printf("Swapped strings: %s %s\n", str1, str2);

    // Example 2: Reverse a string
    reverse_string(str3, str1);
    printf("Reversed string: %s\n", str3);

    // Example 3: Remove duplicates from a string
    remove_duplicates(temp, str1);
    printf("String without duplicates: %s\n", temp);

    return 0;
}

// Function to swap two strings
void swap_strings(char *str1, char *str2) {
    char temp[MAX_STRLEN];
    strcpy(temp, str1);
    strcpy(str1, str2);
    strcpy(str2, temp);
}

// Function to reverse a string
void reverse_string(char *str, char *original) {
    int i, j;
    char temp;

    for (i = 0; i < strlen(original); i++) {
        temp = original[i];
        original[i] = original[strlen(original) - i - 1];
        original[strlen(original) - i - 1] = temp;
    }
}

// Function to remove duplicates from a string
void remove_duplicates(char *str, char *original) {
    int i, j;
    char temp;

    for (i = 0; i < strlen(original); i++) {
        temp = original[i];
        for (j = i + 1; j < strlen(original); j++) {
            if (temp == original[j]) {
                original[j] = '\0';
            }
        }
    }
}