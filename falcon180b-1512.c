//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int word_length;
    int i;
    int num_words = 0;
    Word words[MAX_WORDS];

    // Open input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    // Read file line by line and count words
    while (fgets(line, sizeof(line), file)!= NULL) {
        word_length = 0;
        for (i = 0; i < strlen(line); i++) {
            if (isspace(line[i])) {
                if (word_length > 0) {
                    words[num_words].word[word_length] = '\0';
                    words[num_words].count = 0;
                    num_words++;
                    word_length = 0;
                }
            } else {
                strncat(word, &line[i], 1);
                word_length++;
            }
        }
        if (word_length > 0) {
            words[num_words].word[word_length] = '\0';
            words[num_words].count = 0;
            num_words++;
        }
    }

    // Close input file
    fclose(file);

    // Open output file
    file = fopen("output.txt", "w");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    // Write words to output file
    for (i = 0; i < num_words; i++) {
        fprintf(file, "%s %d\n", words[i].word, words[i].count);
    }

    // Close output file
    fclose(file);

    return 0;
}