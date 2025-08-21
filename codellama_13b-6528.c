//Code Llama-13B DATASET v1.0 Category: Text processing ; Style: puzzling
// Puzzling C Text Processing Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

int main() {
    char str[MAX_SIZE];
    char* ptr;
    int i, j, k;

    // Get input string from user
    printf("Enter a string: ");
    fgets(str, MAX_SIZE, stdin);

    // Remove newline character
    ptr = strchr(str, '\n');
    if (ptr != NULL) {
        *ptr = '\0';
    }

    // Print the string in reverse order
    for (i = strlen(str) - 1; i >= 0; i--) {
        printf("%c", str[i]);
    }
    printf("\n");

    // Reverse the string
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }

    // Print the reversed string
    printf("Reversed string: %s\n", str);

    // Sort the string
    for (i = 0; i < strlen(str) - 1; i++) {
        for (j = i + 1; j < strlen(str); j++) {
            if (str[i] > str[j]) {
                char temp = str[i];
                str[i] = str[j];
                str[j] = temp;
            }
        }
    }

    // Print the sorted string
    printf("Sorted string: %s\n", str);

    // Replace spaces with underscores
    for (i = 0; i < strlen(str); i++) {
        if (str[i] == ' ') {
            str[i] = '_';
        }
    }

    // Print the modified string
    printf("Modified string: %s\n", str);

    return 0;
}