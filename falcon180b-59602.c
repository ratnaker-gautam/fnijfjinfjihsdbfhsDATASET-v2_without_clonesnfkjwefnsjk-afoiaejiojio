//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

#define MAX_LINE_LEN 1000
#define MAX_WORDS 100

typedef struct {
    char *word;
    int count;
} WordFrequency;

int main(int argc, char **argv) {
    FILE *file;
    char line[MAX_LINE_LEN];
    WordFrequency words[MAX_WORDS];
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            for (int i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (num_words == MAX_WORDS) {
                printf("Too many words, ignoring: %s\n", token);
            } else {
                words[num_words].word = strdup(token);
                words[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Total words: %d\n", num_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}