//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog. The swift brown fox jumps over the lazy dog.";
    int i, word_count = 0, character_count = 0;
    char word[20];

    // Calculate the number of words in the text
    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            word_count++;
        }
    }

    // Calculate the number of characters in the text
    for (i = 0; text[i] != '\0'; i++) {
        character_count++;
    }

    // Create an array to store the word frequency
    int frequency[word_count];
    memset(frequency, 0, word_count * sizeof(int));

    // Count the frequency of each word
    i = 0;
    for (char *p = text; *p != '\0'; p++) {
        word[0] = *p;
        word[1] = '\0';
        frequency[i++] = word_count - count_words(word);
    }

    // Print the word frequency
    printf("Word frequency:\n");
    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", word[i], frequency[i]);
    }

    printf("Total number of words: %d\n", word_count);
    printf("Total number of characters: %d\n", character_count);

    return 0;
}

int count_words(char *word) {
    int i = 0, word_count = 0;
    for (i = 0; word[i] != '\0'; i++) {
        if (word[i] == ' ') {
            word_count++;
        }
    }
    return word_count;
}