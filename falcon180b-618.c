//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    const struct word_count *wc1 = a;
    const struct word_count *wc2 = b;

    return strcasecmp(wc1->word, wc2->word);
}

void process_line(char *line, struct word_count words[MAX_WORDS]) {
    char *word = strtok(line, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            if (strcmp(word, "the")!= 0 && strcmp(word, "and")!= 0 && strcmp(word, "a")!= 0) {
                int j;
                for (j = 0; j < MAX_WORDS; j++) {
                    if (strcmp(words[j].word, "") == 0) {
                        strncpy(words[j].word, word, MAX_WORD_LENGTH - 1);
                        words[j].word[MAX_WORD_LENGTH - 1] = '\0';
                        words[j].count = 1;
                        break;
                    }
                }
            }
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(struct word_count words[MAX_WORDS]) {
    qsort(words, MAX_WORDS, sizeof(struct word_count), compare_words);

    printf("Word counts:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    FILE *input_file;
    char line[1024];
    struct word_count words[MAX_WORDS];

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        process_line(line, words);
    }

    fclose(input_file);

    print_word_counts(words);

    return 0;
}