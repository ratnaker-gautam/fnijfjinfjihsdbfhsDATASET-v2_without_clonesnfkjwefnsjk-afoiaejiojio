//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MESSAGE_LEN 512
#define THRESHOLD 5
#define KEYWORD_COUNT 5

const char *keywords[KEYWORD_COUNT] = {"win", "free", "click", "buy", "promo"};

void to_lowercase(char *message) {
    for(int i = 0; message[i]; i++) {
        message[i] = tolower(message[i]);
    }
}

int contains_keyword(const char *message) {
    for(int i = 0; i < KEYWORD_COUNT; i++) {
        if(strstr(message, keywords[i]) != NULL) {
            return 1; // Found a keyword
        }
    }
    return 0; // No keywords found
}

int count_keywords(const char *message) {
    int count = 0;
    for(int i = 0; i < KEYWORD_COUNT; i++) {
        if(strstr(message, keywords[i]) != NULL) {
            count++;
        }
    }
    return count;
}

void shape_shifting_detection(const char *message) {
    int keyword_count = count_keywords(message);
    if (keyword_count > THRESHOLD) {
        printf("Spam detected! Keywords flagged: %d\n", keyword_count);
    } else {
        printf("Message is clean. No spam detected.\n");
    }
}

void read_messages() {
    char message[MESSAGE_LEN];
    
    printf("Enter messages (type 'exit' to end):\n");
    while (1) {
        printf("> ");
        fgets(message, MESSAGE_LEN, stdin);
        
        // Remove newline character
        message[strcspn(message, "\n")] = 0;

        if (strcmp(message, "exit") == 0) {
            break;
        }

        to_lowercase(message);
        printf("Analyzing message: %s\n", message);
        shape_shifting_detection(message);
    }
}

int main() {
    printf("Welcome to the Shape-Shifting Spam Detection System!\n");
    read_messages();
    printf("Thank you for using the system. Goodbye!\n");
    return 0;
}