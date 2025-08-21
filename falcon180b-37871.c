//Falcon-180B DATASET v1.0 Category: Text processing ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 100

struct word_count {
    char *word;
    int count;
};

int main(int argc, char **argv) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *words[MAX_WORDS];
    struct word_count *word_counts[MAX_WORDS];
    int num_words = 0;
    int i;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s FILENAME\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file '%s'\n", argv[1]);
        exit(2);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v.,?!;:");
        while (word!= NULL) {
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, words[i]) == 0) {
                    word_counts[i]->count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    fprintf(stderr, "Too many words\n");
                    exit(3);
                }
                words[num_words] = strdup(word);
                word_counts[num_words] = malloc(sizeof(struct word_count));
                word_counts[num_words]->word = words[num_words];
                word_counts[num_words]->count = 1;
                num_words++;
            }
            word = strtok(NULL, " \t\n\r\f\v.,?!;:");
        }
    }

    fclose(file);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i]->word, word_counts[i]->count);
    }

    for (i = 0; i < num_words; i++) {
        free(word_counts[i]);
        free(words[i]);
    }

    return 0;
}