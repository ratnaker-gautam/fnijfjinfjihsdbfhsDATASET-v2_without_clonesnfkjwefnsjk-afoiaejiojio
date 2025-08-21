//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void string_manipulation(char *str, int len, int num_ops) {
    // Allocate memory for the modified string
    char *new_str = malloc(len + 1);
    
    // Copy the original string to the new string
    strcpy(new_str, str);

    // Perform the specified number of string operations
    for (int i = 0; i < num_ops; i++) {
        // Get the operation type
        char op;
        scanf(" %c", &op);

        // Perform the operation
        switch (op) {
            case 'C':
                // Convert the next character to uppercase
                new_str[i] = toupper(new_str[i]);
                break;
            case 'L':
                // Convert the next character to lowercase
                new_str[i] = tolower(new_str[i]);
                break;
            case 'R':
                // Reverse the next two characters
                char temp = new_str[i];
                new_str[i] = new_str[i + 1];
                new_str[i + 1] = temp;
                i++; // Skip the next character
                break;
            case 'D':
                // Delete the next character
                memmove(&new_str[i], &new_str[i + 1], len - i);
                len--; // Decrease the length of the string
                i--; // Go back one character
                break;
            case 'I':
                // Insert the next character
                char ch;
                scanf(" %c", &ch);
                memmove(&new_str[i + 1], &new_str[i], len - i + 1);
                new_str[i] = ch;
                len++; // Increase the length of the string
                break;
            default:
                // Invalid operation
                printf("Invalid operation: %c\n", op);
                break;
        }
    }

    // Print the modified string
    printf("%s\n", new_str);

    // Free the allocated memory
    free(new_str);
}

int main() {
    // Get the input string and the number of operations
    char str[101];
    int len, num_ops;
    scanf("%s %d %d", str, &len, &num_ops);

    // Perform the string manipulation operations
    string_manipulation(str, len, num_ops);

    return 0;
}