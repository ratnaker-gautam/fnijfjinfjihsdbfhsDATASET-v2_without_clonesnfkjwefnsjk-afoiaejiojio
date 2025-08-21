//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

struct word_count {
    char *word;
    int count;
};

int main(int argc, char *argv[]) {

    FILE *file;
    char line[1024];
    char *word;
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.!?;:\"'");

        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words in file\n");
                fclose(file);
                return 1;
            }

            word = malloc(strlen(token) + 1);
            strcpy(word, token);

            for (int i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }

            int j = 0;
            while (j < num_words && strcmp(words[j].word, word)!= 0) {
                j++;
            }

            if (j == num_words) {
                words[num_words].word = word;
                words[num_words].count = 1;
                num_words++;
            } else {
                words[j].count++;
            }

            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    printf("Word count:\n");

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}