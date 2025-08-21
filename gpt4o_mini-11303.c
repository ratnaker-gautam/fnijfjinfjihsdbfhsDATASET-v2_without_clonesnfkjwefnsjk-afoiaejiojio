//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function to convert a string to uppercase
void to_uppercase(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to eliminate extra spaces in a string
void trim_spaces(char *str) {
    char *p = str;
    char *q = str;

    // Skip initial spaces
    while (*p == ' ') {
        p++;
    }

    // Remove extra spaces
    while (*p) {
        *q = *p++;
        if (*q != ' ' || (q != str && *(q - 1) != ' ')) {
            q++;
        }
    }

    // Null terminate the trimmed string
    *q = '\0';

    // Trim trailing space
    if (q != str && *(q - 1) == ' ') {
        *(q - 1) = '\0';
    }
}

// Function to reverse a string
void reverse_string(char *str) {
    int len = strlen(str);
    for(int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to find and replace a substring
void find_and_replace(char *str, const char *old_sub, const char *new_sub) {
    char buffer[MAX_LENGTH];
    char *pos;

    // Make sure the old substring is present in the original string
    if (!(pos = strstr(str, old_sub))) {
        return;
    }

    // Create buffer for the new string
    int old_len = strlen(old_sub);
    int new_len = strlen(new_sub);
    int buffer_index = 0;

    while ((pos = strstr(str, old_sub)) != NULL) {
        // Copy the portion before the old substring
        int len = pos - str;
        strncpy(buffer + buffer_index, str, len);
        buffer_index += len;

        // Copy the new substring
        strcpy(buffer + buffer_index, new_sub);
        buffer_index += new_len;

        // Move past the old substring
        str = pos + old_len;
    }

    // Copy the rest of the original string
    strcpy(buffer + buffer_index, str);
    strcpy(str, buffer);
}

// Function to count the number of words in a string
int count_words(const char *str) {
    int count = 0;
    int in_word = 0;

    while (*str) {
        if (isspace(*str)) {
            in_word = 0; // End of a word
        } else if (!in_word) {
            in_word = 1; // Start of a new word
            count++;
        }
        str++;
    }
    return count;
}

// Function to input a string and handle memory
char* input_string() {
    char *buffer = (char *)malloc(MAX_LENGTH);
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    printf("Enter a string (max %d characters): ", MAX_LENGTH - 1);
    fgets(buffer, MAX_LENGTH, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
    return buffer;
}

int main() {
    char *input_string_buffer = input_string();

    printf("Original String: %s\n", input_string_buffer);

    to_uppercase(input_string_buffer);
    printf("Uppercase String: %s\n", input_string_buffer);

    trim_spaces(input_string_buffer);
    printf("Trimmed String: %s\n", input_string_buffer);

    reverse_string(input_string_buffer);
    printf("Reversed String: %s\n", input_string_buffer);

    char old_sub[MAX_LENGTH], new_sub[MAX_LENGTH];
    printf("Enter substring to replace: ");
    fgets(old_sub, MAX_LENGTH, stdin);
    old_sub[strcspn(old_sub, "\n")] = 0; // Remove newline character

    printf("Enter new substring: ");
    fgets(new_sub, MAX_LENGTH, stdin);
    new_sub[strcspn(new_sub, "\n")] = 0; // Remove newline character

    find_and_replace(input_string_buffer, old_sub, new_sub);
    printf("String after replacement: %s\n", input_string_buffer);

    int word_count = count_words(input_string_buffer);
    printf("Word count: %d\n", word_count);

    free(input_string_buffer); // Free allocated memory
    return 0;
}