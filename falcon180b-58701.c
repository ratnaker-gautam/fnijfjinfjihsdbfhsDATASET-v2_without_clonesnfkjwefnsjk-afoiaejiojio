//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN + 1];
    int count;
} WordCount;

void read_file(FILE *file, WordCount words[MAX_WORDS]) {
    char line[1024];
    char *word;
    int i = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            if (i >= MAX_WORDS) {
                break;
            }

            strcpy(words[i].word, word);
            words[i].count = 1;

            i++;

            word = strtok(NULL, ",.?!;:");
        }
    }
}

void print_word_counts(WordCount words[MAX_WORDS], int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    WordCount words[MAX_WORDS];
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    read_file(file, words);
    fclose(file);

    num_words = 0;

    while (num_words < MAX_WORDS && words[num_words].word[0]!= '\0') {
        num_words++;
    }

    print_word_counts(words, num_words);

    return 0;
}