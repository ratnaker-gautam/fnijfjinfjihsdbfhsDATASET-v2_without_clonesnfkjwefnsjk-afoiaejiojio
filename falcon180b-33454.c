//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: enthusiastic
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 100

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        exit(1);
    }

    char line[1024];
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int len = strlen(word);
            if (len > MAX_WORD_LEN) {
                printf("Warning: word '%s' is too long and will be truncated.\n", word);
                len = MAX_WORD_LEN;
            }
            strncpy(words[num_words].word, word, len);
            words[num_words].word[len] = '\0';
            words[num_words].count++;
            num_words++;

            if (num_words >= MAX_WORDS) {
                printf("Error: too many words in file.\n");
                exit(1);
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}