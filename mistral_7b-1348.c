//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 100
#define NUM_KEYWORDS 5

// Keywords for love sentiment
const char *love_keywords[NUM_KEYWORDS] = {
    "love",
    "heart",
    "passion",
    "romance",
    "kiss"
};

// Keywords for heartbreak sentiment
const char *heartbreak_keywords[NUM_KEYWORDS] = {
    "hate",
    "pain",
    "heartbroken",
    "tears",
    "sorrow"
};

int main() {
    char input[MAX_LINE_LENGTH];
    int num_love_keywords = 0, num_heartbreak_keywords = 0;

    printf("Enter a romantic line: ");
    fgets(input, MAX_LINE_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    for (int i = 0; i < NUM_KEYWORDS; i++) {
        // Convert to lowercase for case-insensitive comparison
        for (int j = 0; input[j]; j++) {
            input[j] = tolower(input[j]);
        }

        // Love keywords
        if (strstr(input, love_keywords[i])) {
            num_love_keywords++;
            break;
        }

        // Heartbreak keywords
        if (strstr(input, heartbreak_keywords[i])) {
            num_heartbreak_keywords++;
            break;
        }
    }

    if (num_love_keywords > num_heartbreak_keywords) {
        printf("Your sentiment is love!\n");
    } else if (num_love_keywords < num_heartbreak_keywords) {
        printf("Your sentiment is heartbreak.\n");
    } else {
        printf("Your sentiment is ambiguous.\n");
    }

    return 0;
}