//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PATTERN_LEN 1024
#define MAX_LINE_LEN 2048

// Function to tokenize a line of text
int tokenize(char* line, char* tokens[]) {
    int num_tokens = 0;
    char* token = strtok(line, " \t\n\r");
    while (token!= NULL) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " \t\n\r");
    }
    tokens[num_tokens] = NULL;
    return num_tokens;
}

// Function to match a pattern against a line of text
int match_pattern(char* line, char* pattern) {
    int i, j;
    for (i = 0; i < strlen(line); i++) {
        if (isalpha(line[i])) {
            for (j = 0; j < strlen(pattern); j++) {
                if (tolower(line[i]) == tolower(pattern[j])) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// Function to check if a line of text contains a pattern
int contains_pattern(char* line, char* pattern) {
    int i;
    for (i = 0; i < strlen(line); i++) {
        if (isalpha(line[i])) {
            if (tolower(line[i]) == tolower(pattern[0])) {
                if (match_pattern(line + i, pattern)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

int main() {
    FILE* fp;
    char line[MAX_LINE_LEN];
    char pattern[MAX_PATTERN_LEN];

    // Open the log file for reading
    fp = fopen("logfile.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    // Read the pattern from the user
    printf("Enter a pattern to search for: ");
    fgets(pattern, MAX_PATTERN_LEN, stdin);
    pattern[strcspn(pattern, "\n")] = '\0';

    // Read each line from the log file
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        // Tokenize the line
        char* tokens[MAX_LINE_LEN];
        int num_tokens = tokenize(line, tokens);

        // Check each token for the pattern
        int found_pattern = 0;
        for (int i = 0; i < num_tokens; i++) {
            if (contains_pattern(tokens[i], pattern)) {
                found_pattern = 1;
                break;
            }
        }

        // Print the line if the pattern is found
        if (found_pattern) {
            printf("%s\n", line);
        }
    }

    // Close the log file
    fclose(fp);

    return 0;
}