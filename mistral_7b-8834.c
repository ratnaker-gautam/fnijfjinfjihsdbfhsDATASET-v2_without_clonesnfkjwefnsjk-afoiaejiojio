//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_QUOTES 100
#define QUOTE_LENGTH 100

typedef struct Quote {
    char quote[QUOTE_LENGTH];
} Quote;

int main() {
    FILE *happiness_file = fopen("happiness.txt", "r");
    FILE *smile_file = fopen("smile.txt", "w");
    Quote quotes[MAX_QUOTES];
    int num_quotes = 0;

    if (!happiness_file || !smile_file) {
        perror("Error opening file(s).");
        if (smile_file) fclose(smile_file);
        if (happiness_file) fclose(happiness_file);
        exit(EXIT_FAILURE);
    }

    printf("Reading quotes from happiness.txt...\n");

    while (fgets(quotes[num_quotes].quote, sizeof(quotes[num_quotes].quote), happiness_file) != NULL) {
        num_quotes++;
        if (num_quotes >= MAX_QUOTES) {
            fprintf(stderr, "Too many quotes! Increase MAX_QUOTES.\n");
            break;
        }
        printf("Quote %d: %s", num_quotes, quotes[num_quotes].quote);

        if (fprintf(smile_file, "%s", quotes[num_quotes].quote) < 0) {
            perror("Error writing to smile.txt.");
            break;
        }

        if (num_quotes % 5 == 0) {
            printf("\nPrinted %d quotes so far.\n", num_quotes);
        }
    }

    if (num_quotes > 0) {
        printf("\nWriting %d quote(s) to smile.txt...\n", num_quotes);

        Quote my_quotes[3] = {
            {"Life is short. Smile while you still have teeth.", },
            {"Keep your face always toward the sunshine - and shadows will fall behind you.", },
            {"We don't realize that, some day we will be old enough to start reading fairy tales again.", }
        };

        for (int i = 0; i < 3; i++) {
            if (fprintf(smile_file, "%s\n", my_quotes[i].quote) < 0) {
                perror("Error writing to smile.txt.");
                break;
            }
        }
    }

    printf("\nDone! Quotes have been printed and saved to smile.txt.\n");

    fclose(happiness_file);
    fclose(smile_file);

    return EXIT_SUCCESS;
}