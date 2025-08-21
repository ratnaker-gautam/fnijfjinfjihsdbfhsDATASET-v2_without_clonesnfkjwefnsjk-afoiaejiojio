//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 512
#define SPAM_THRESHOLD 5

// Function to normalize the text by making it lowercase and removing punctuation.
char* normalize_text(char* text) {
    static char normalized[MAX_LENGTH];
    int j = 0;
    
    for (int i = 0; text[i] != '\0' && i < MAX_LENGTH; i++) {
        char ch = text[i];
        
        if (isalpha(ch) || isspace(ch)) {
            normalized[j++] = tolower(ch);
        }
    }

    normalized[j] = '\0'; // Null-terminate the string
    return normalized;
}

// Function to count occurrences of a keyword in the normalized text.
int count_keywords(char* text, char* keyword) {
    int count = 0;
    char* position = text;

    while ((position = strstr(position, keyword)) != NULL) {
        count++;
        position += strlen(keyword); // Move past the current match
    }

    return count;
}

// Function to classify a message as spam or not based on keyword density
int classify_message(char* message, char* keywords[], int num_keywords) {
    char* normalized_message = normalize_text(message);
    int total_count = 0;

    for (int i = 0; i < num_keywords; i++) {
        total_count += count_keywords(normalized_message, keywords[i]);
    }

    return (total_count >= SPAM_THRESHOLD);
}

int main() {
    char input[MAX_LENGTH];
    char* keywords[] = {"win", "free", "money", "prize", "limited", "offer", "act now", "click", "buy", "discount"};
    int num_keywords = sizeof(keywords) / sizeof(keywords[0]);

    printf("Welcome to Spam Detection System!\n");
    printf("Please enter your message (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove trailing newline character
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        if (classify_message(input, keywords, num_keywords)) {
            printf("Alert: This message is classified as spam!\n");
        } else {
            printf("This message seems legitimate.\n");
        }
    }

    return 0;
}