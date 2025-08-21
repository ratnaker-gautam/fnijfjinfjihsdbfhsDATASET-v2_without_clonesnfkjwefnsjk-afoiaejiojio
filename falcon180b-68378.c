//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100
#define MIN_WORD_LENGTH 3

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char **argv) {
    FILE *file;
    char line[1024];
    char *token;
    struct word_count words[MAX_WORDS];
    int num_words = 0;
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file '%s'\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Convert to lowercase and remove non-alphabetic characters
            int length = strlen(token);
            char *p = token;
            while (*p!= '\0') {
                if (isalpha(*p)) {
                    *p = tolower(*p);
                } else {
                    *p = '\0';
                }
                p++;
            }

            // Ignore words that are too short or too long
            if (strlen(token) >= MIN_WORD_LENGTH && strlen(token) <= MAX_WORD_LENGTH) {
                // Check if word is already in the list
                for (i = 0; i < num_words; i++) {
                    if (strcmp(words[i].word, token) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                // Add new word to the list
                if (i == num_words) {
                    strncpy(words[num_words].word, token, MAX_WORD_LENGTH);
                    words[num_words].count = 1;
                    num_words++;
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    // Print the results
    printf("Total number of words: %d\n", num_words);
    printf("Top 10 most frequent words:\n");
    for (i = 0; i < num_words && i < 10; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}