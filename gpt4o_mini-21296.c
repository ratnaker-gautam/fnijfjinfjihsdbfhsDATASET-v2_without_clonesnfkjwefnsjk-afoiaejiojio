//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function prototypes
char* get_input_string();
char* preprocess_string(char* input);
int is_palindrome(char* str);
void cleanup(char* ptr);

int main() {
    char *input_string = NULL;
    char *processed_string = NULL;

    printf("Welcome to the Palindrome Checker!\n");
    printf("You can test multiple strings. Enter 'exit' to quit.\n");

    while (1) {
        input_string = get_input_string();
        if (strcmp(input_string, "exit") == 0) {
            printf("Exiting the Palindrome Checker. Goodbye!\n");
            free(input_string);
            break;
        }

        processed_string = preprocess_string(input_string);
        if (processed_string == NULL) {
            printf("Error in processing string. Please try again.\n");
            free(input_string);
            continue;
        }

        if (is_palindrome(processed_string)) {
            printf("\"%s\" is a Palindrome.\n", input_string);
        } else {
            printf("\"%s\" is not a Palindrome.\n", input_string);
        }

        cleanup(processed_string);
        free(input_string);
    }

    return 0;
}

// Function to get a string input from the user.
char* get_input_string() {
    char *buffer = (char*)malloc(MAX_LENGTH * sizeof(char));
    if (buffer == NULL) {
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    printf("Enter a string: ");
    fgets(buffer, MAX_LENGTH, stdin);
    
    // Remove newline character if it's present
    buffer[strcspn(buffer, "\n")] = '\0';
    return buffer;
}

// Function to preprocess the string for palindrome check.
char* preprocess_string(char* input) {
    int len = strlen(input);
    char *processed = (char*)malloc((len + 1) * sizeof(char));

    if (processed == NULL) {
        printf("Memory allocation failed during preprocessing!\n");
        return NULL;
    }

    int j = 0;
    for (int i = 0; i < len; i++) {
        if (isalnum((unsigned char)input[i])) { // Check if the character is alphanumeric
            processed[j++] = tolower((unsigned char)input[i]);
        }
    }
    processed[j] = '\0'; // Null-terminate the processed string
    return processed;
}

// Function to check if a string is a palindrome.
int is_palindrome(char* str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        if (str[left] != str[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // It is a palindrome
}

// Cleanup function for memory management
void cleanup(char* ptr) {
    free(ptr);
}