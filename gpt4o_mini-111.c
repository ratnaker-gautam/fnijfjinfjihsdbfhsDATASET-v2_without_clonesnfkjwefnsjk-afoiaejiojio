//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 256

// Function to convert a string to uppercase
void to_uppercase(char *line) {
    for (int i = 0; line[i]; i++) {
        line[i] = toupper((unsigned char)(line[i]));
    }
}

// Function to count vowels in a string
int count_vowels(const char *line) {
    int count = 0;
    char vowels[] = "AEIOU";
    for (int i = 0; line[i]; i++) {
        if (strchr(vowels, toupper((unsigned char)(line[i])))) {
            count++;
        }
    }
    return count;
}

// Function to reverse a string
void reverse_string(char *line) {
    int len = strlen(line);
    for (int i = 0; i < len / 2; i++) {
        char temp = line[i];
        line[i] = line[len - i - 1];
        line[len - i - 1] = temp;
    }
}

// Function to process text lines
void process_lines(char lines[MAX_LINES][MAX_LINE_LENGTH], int count) {
    for (int i = 0; i < count; i++) {
        printf("Original: %s", lines[i]);
        
        to_uppercase(lines[i]);
        printf("Uppercase: %s", lines[i]);
        
        int vowels = count_vowels(lines[i]);
        printf("Vowel Count: %d\n", vowels);
        
        reverse_string(lines[i]);
        printf("Reversed: %s\n\n", lines[i]);
    }
}

int main() {
    char lines[MAX_LINES][MAX_LINE_LENGTH];
    int line_count = 0;

    printf("Enter text lines (type 'END' to finish):\n");

    // Read lines from user until 'END' is entered
    while (line_count < MAX_LINES) {
        fgets(lines[line_count], MAX_LINE_LENGTH, stdin);
        // Remove newline character if present
        lines[line_count][strcspn(lines[line_count], "\n")] = 0;

        if (strcmp(lines[line_count], "END") == 0) {
            break;
        }

        line_count++;
    }

    printf("\nProcessing lines...\n");
    process_lines(lines, line_count);

    return 0;
}