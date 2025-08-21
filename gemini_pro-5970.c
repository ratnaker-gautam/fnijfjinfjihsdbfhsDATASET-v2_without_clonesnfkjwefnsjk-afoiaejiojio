//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAXWORD 255
#define MAXSIZE 5000

int main() {
    char text[MAXSIZE];
    char words[MAXWORD];
    int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;
    double pos, neg, neu, avg;
    FILE *fp;

    // Open the text file
    fp = fopen("text.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Read the text file into a string
    while (fgets(text, MAXSIZE, fp) != NULL) {
        // Convert the text to lowercase
        for (i = 0; text[i]; i++) {
            text[i] = tolower(text[i]);
        }

        // Tokenize the text into words
        i = 0;
        while (text[i]) {
            j = 0;
            while (text[i] && !isspace(text[i])) {
                words[j++] = text[i++];
            }
            words[j] = '\0';
            if (j > 0) {
                // Check if the word is positive or negative
                if (strcmp(words, "good") == 0 || strcmp(words, "great") == 0 || strcmp(words, "excellent") == 0) {
                    pos++;
                } else if (strcmp(words, "bad") == 0 || strcmp(words, "horrible") == 0 || strcmp(words, "terrible") == 0) {
                    neg++;
                } else {
                    neu++;
                }
            }
            i++;
        }
    }

    // Close the text file
    fclose(fp);

    // Calculate the average sentiment
    avg = (pos - neg) / (pos + neg + neu);

    // Print the sentiment analysis results
    printf("Positive words: %.2f%%\n", pos / (pos + neg + neu) * 100);
    printf("Negative words: %.2f%%\n", neg / (pos + neg + neu) * 100);
    printf("Neutral words: %.2f%%\n", neu / (pos + neg + neu) * 100);
    printf("Average sentiment: %.2f\n", avg);

    return 0;
}