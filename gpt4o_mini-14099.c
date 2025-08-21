//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUOTES 5
#define MAX_LENGTH 100

void display_quotes(char **quotes, int count) {
    printf("\nHere are your favorite quotes:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", i + 1, quotes[i]);
    }
}

void free_memory(char **quotes, int count) {
    for (int i = 0; i < count; i++) {
        free(quotes[i]);
    }
    free(quotes);
}

int main() {
    printf("Welcome to the Favorite Quotes Collector!\n");
    printf("We are excited to hear what inspires you.\n");

    // Dynamic memory allocation for an array of strings
    char **quotes = (char **)malloc(MAX_QUOTES * sizeof(char *));
    if (quotes == NULL) {
        fprintf(stderr, "Memory allocation failed. Please try again later.\n");
        return 1;
    }

    // Input the favorite quotes from the user
    for (int i = 0; i < MAX_QUOTES; i++) {
        quotes[i] = (char *)malloc(MAX_LENGTH * sizeof(char));
        if (quotes[i] == NULL) {
            fprintf(stderr, "Memory allocation for quote %d failed. Exiting...\n", i + 1);
            free_memory(quotes, i);
            return 1;
        }

        printf("Enter quote %d (max %d characters): ", i + 1, MAX_LENGTH - 1);
        fgets(quotes[i], MAX_LENGTH, stdin);
        
        // Remove newline character if it's there
        size_t len = strlen(quotes[i]);
        if (len > 0 && quotes[i][len - 1] == '\n') {
            quotes[i][len - 1] = '\0';
        }
    }

    display_quotes(quotes, MAX_QUOTES);

    free_memory(quotes, MAX_QUOTES);
    printf("\nThank you for sharing your favorite quotes with us!\n");
    printf("Remember, what inspires you can inspire others too.\n");

    return 0;
}