//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1000];
    char *word;
    char *delimiters = ",.?!;:\"'()[]{}<>";
    int i, j, num_words;
    WordCount top_words[MAX_WORDS];
    memset(top_words, 0, sizeof(top_words));

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        num_words = 0;
        word = strtok(line, delimiters);
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                break;
            }
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            for (j = 0; j < num_words; j++) {
                if (strcmp(word, top_words[j].word) == 0) {
                    top_words[j].count++;
                    break;
                }
            }
            if (j == num_words) {
                strncpy(top_words[num_words].word, word, MAX_WORD_LENGTH);
                top_words[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, delimiters);
        }
    }

    fclose(file);

    printf("Top %d most frequent words:\n", MAX_WORDS);
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", top_words[i].word, top_words[i].count);
    }

    return 0;
}