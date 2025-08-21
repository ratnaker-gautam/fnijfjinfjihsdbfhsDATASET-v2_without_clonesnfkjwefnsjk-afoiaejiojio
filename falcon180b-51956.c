//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000 // Maximum number of words to consider
#define MIN_WORD_LEN 3 // Minimum length of a word to consider

typedef struct {
    char word[100]; // Word to be considered
    int count; // Count of occurrences of this word
} Word;

int compare(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int is_spam(char *email_body, Word *words, int num_words) {
    int spam_count = 0;
    int i;
    for (i = 0; i < num_words; i++) {
        if (strstr(email_body, words[i].word)!= NULL) {
            spam_count++;
        }
    }
    if (spam_count >= 3) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *fp;
    char line[1000];
    char *word;
    Word words[MAX_WORDS];
    int num_words = 0;
    int i;

    // Open the file containing the training data
    fp = fopen("spam_data.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open file\n");
        exit(1);
    }

    // Read the words from the file and store them in an array
    while (fgets(line, sizeof(line), fp)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (strlen(word) >= MIN_WORD_LEN) {
                strcpy(words[num_words].word, word);
                num_words++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    // Sort the words in alphabetical order
    qsort(words, num_words, sizeof(Word), compare);

    // Test the spam detection system
    char email_body[10000];
    while (fgets(email_body, sizeof(email_body), stdin)!= NULL) {
        if (is_spam(email_body, words, num_words)) {
            printf("Spam detected!\n");
        } else {
            printf("No spam detected.\n");
        }
    }

    return 0;
}