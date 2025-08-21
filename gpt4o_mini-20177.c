//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TEXT_LENGTH 1024
#define SPAM_KEYWORDS 5

typedef struct {
    char keyword[50];
} SpamKeyword;

void initialize_keywords(SpamKeyword *keywords) {
    strcpy(keywords[0].keyword, "buy now");
    strcpy(keywords[1].keyword, "free");
    strcpy(keywords[2].keyword, "limited time");
    strcpy(keywords[3].keyword, "click here");
    strcpy(keywords[4].keyword, "subscribe");
}

bool is_spam(const char *text, SpamKeyword *keywords) {
    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(text, keywords[i].keyword) != NULL) {
            return true;
        }
    }
    return false;
}

void transform_text(char *text) {
    for (int i = 0; text[i] != '\0'; i++) {
        // Shifting characters to create a transformation effect
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (text[i] + 1 - 'a') % 26 + 'a';
        } else if (text[i] >= 'A' && text[i] <= 'Z') {
            text[i] = (text[i] + 1 - 'A') % 26 + 'A';
        }
    }
}

int main() {
    char input_text[MAX_TEXT_LENGTH];
    SpamKeyword keywords[SPAM_KEYWORDS];

    // Initialize spam keywords
    initialize_keywords(keywords);

    printf("Enter text to analyze for spam:\n");
    fgets(input_text, MAX_TEXT_LENGTH, stdin);
    
    // Remove trailing newline from fgets
    input_text[strcspn(input_text, "\n")] = 0;

    // Transform text (shift characters for fun)
    transform_text(input_text);
    
    printf("Transformed Text: %s\n", input_text);

    // Analyze for spam
    if (is_spam(input_text, keywords)) {
        printf("The input text is considered SPAM.\n");
    } else {
        printf("The input text is NOT considered SPAM.\n");
    }

    return 0;
}