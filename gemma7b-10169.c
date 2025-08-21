//Gemma-7B DATASET v1.0 Category: Data mining ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

void analyze_text(char *text) {
    int i, word_count = 0, char_count = 0, unique_words = 0;
    char **words = NULL;

    // Calculate the number of words and characters in the text
    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            word_count++;
        }
        char_count++;
    }

    // Allocate memory for the words array
    words = (char **)malloc(word_count * sizeof(char *));

    // Extract words from the text and store them in the array
    i = 0;
    for (char *word = strtok(text, " "); word; word = strtok(NULL, " ")) {
        words[i++] = word;
    }

    // Calculate the number of unique words
    for (i = 0; words[i] != NULL; i++) {
        int found = 0;
        for (int j = 0; words[j] != NULL && j != i; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                found = 1;
            }
        }
        if (!found) {
            unique_words++;
        }
    }

    // Print the results
    printf("Number of words: %d\n", word_count);
    printf("Number of unique words: %d\n", unique_words);
    printf("Percentage of unique words: %.2f%\n", (unique_words * 100.0) / word_count);
}

int main() {
    char text[] = "This is a sample text with many words. Some words are repeated. But there are also some unique words. The number of unique words in this text is high.";

    analyze_text(text);

    return 0;
}