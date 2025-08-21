//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    WordCount counts[MAX_WORDS];
    int num_words = 0;
    int i;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *p = line;
        while (*p!= '\0') {
            if (isspace(*p)) {
                *p = '\0';
            }
            p++;
        }
        p = line;
        while (*p!= '\0') {
            if (isalpha(*p)) {
                strcpy(word, p);
                p += strlen(p);
                while (p < line + strlen(line) && isspace(*p)) {
                    p++;
                }
                if (num_words >= MAX_WORDS) {
                    fprintf(stderr, "Error: Reached maximum number of words (%d)\n", MAX_WORDS);
                    fclose(file);
                    return 1;
                }
                counts[num_words].word[0] = '\0';
                strcat(counts[num_words].word, word);
                counts[num_words].count = 1;
                num_words++;
            } else {
                p++;
            }
        }
    }

    fclose(file);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", counts[i].word, counts[i].count);
    }

    return 0;
}