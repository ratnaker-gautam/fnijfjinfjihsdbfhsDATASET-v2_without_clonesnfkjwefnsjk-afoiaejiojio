//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRINGS 100
#define MAX_LENGTH 256

// Function to concatenate strings
void concatenate_strings(char *destination, const char *source) {
    strcat(destination, source);
}

// Function to count occurrences of a character in a string
int count_characters(const char *str, char ch) {
    int count = 0;
    while (*str) {
        if (*str == ch) {
            count++;
        }
        str++;
    }
    return count;
}

// Function to find the length of the longest word in a string
int length_of_longest_word(const char *str) {
    int maxLength = 0;
    int currentLength = 0;

    while (*str) {
        if (*str == ' ' || *str == '\n' || *str == '\t') {
            if (currentLength > maxLength) {
                maxLength = currentLength;
            }
            currentLength = 0; // Reset current length
        } else {
            currentLength++;
        }
        str++;
    }
    return (currentLength > maxLength) ? currentLength : maxLength;
}

// Function to extract substrings
void extract_substring(const char *source, int startIndex, int length, char *destination) {
    strncpy(destination, source + startIndex, length);
    destination[length] = '\0'; // Null-terminate the substring
}

int main() {
    char strings[MAX_STRINGS][MAX_LENGTH];
    int num_strings = 0;
    char concatenated_result[MAX_LENGTH * MAX_STRINGS] = "";
    char substring[MAX_LENGTH];
    char char_to_count;
    
    printf("Enter up to %d strings, each up to %d characters (input 'END' to stop):\n", MAX_STRINGS, MAX_LENGTH - 1);
    
    while (num_strings < MAX_STRINGS) {
        fgets(strings[num_strings], MAX_LENGTH, stdin);
        // Remove newline character
        strings[num_strings][strcspn(strings[num_strings], "\n")] = 0;

        if (strcmp(strings[num_strings], "END") == 0) {
            break;
        }

        concatenate_strings(concatenated_result, strings[num_strings]);
        num_strings++;
    }

    printf("\nConcatenated Result:\n%s\n", concatenated_result);
    
    printf("\nEnter a character to count its occurrences in the concatenated string: ");
    scanf(" %c", &char_to_count);
    
    int count = count_characters(concatenated_result, char_to_count);
    printf("Character '%c' occurs %d times in the concatenated string.\n", char_to_count, count);

    printf("\nLength of the longest word in the concatenated string: %d\n", length_of_longest_word(concatenated_result));

    int start_index, length;
    printf("\nExtract a substring from the concatenated result.\n");
    printf("Enter start index (0-based): ");
    scanf("%d", &start_index);
    printf("Enter the length of the substring: ");
    scanf("%d", &length);
    
    if (start_index < 0 || start_index >= strlen(concatenated_result)) {
        printf("Invalid start index.\n");
    } else if (length < 0 || start_index + length > strlen(concatenated_result)) {
        printf("Invalid length for the substring.\n");
    } else {
        extract_substring(concatenated_result, start_index, length, substring);
        printf("Extracted substring: \"%s\"\n", substring);
    }

    return 0;
}