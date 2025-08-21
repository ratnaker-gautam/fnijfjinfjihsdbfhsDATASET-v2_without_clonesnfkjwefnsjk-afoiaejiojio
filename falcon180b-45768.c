//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    int word_count = 0;
    int letter_count = 0;
    int sentence_count = 0;

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Remove trailing newline character
    sentence[strcspn(sentence, "\n")] = '\0';

    // Convert sentence to lowercase
    for (int i = 0; i < strlen(sentence); i++) {
        sentence[i] = tolower(sentence[i]);
    }

    // Count words
    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        if (strlen(word) > MAX_WORD_LENGTH) {
            printf("Error: Word is too long.\n");
            exit(1);
        }
        word_count++;
        letter_count += strlen(word);
        word = strtok(NULL, " ");
    }

    // Count letters
    char *letter = sentence;
    while (*letter!= '\0') {
        if (!isalpha(*letter)) {
            printf("Error: Sentence contains non-letter characters.\n");
            exit(1);
        }
        letter_count++;
        letter++;
    }

    // Count sentences
    char *punctuation = ".?!;:";
    char *sentence_start = sentence;
    while (*sentence_start!= '\0') {
        if (strchr(punctuation, *sentence_start)!= NULL) {
            sentence_count++;
        }
        sentence_start++;
    }

    printf("Word count: %d\n", word_count);
    printf("Letter count: %d\n", letter_count);
    printf("Sentence count: %d\n", sentence_count);

    return 0;
}