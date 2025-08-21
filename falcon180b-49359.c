//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100

struct word {
    char *text;
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word *word_a = (struct word *)a;
    struct word *word_b = (struct word *)b;

    return strcmp(word_a->text, word_b->text);
}

void print_word_counts(struct word *word_array, int num_words) {
    qsort(word_array, num_words, sizeof(struct word), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_array[i].text, word_array[i].count);
    }
}

int main() {
    FILE *file;
    char line[256];
    char *token;
    struct word word_array[MAX_WORDS];
    int num_words = 0;

    file = fopen("resume.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, ",.!?;:\"'");

        while (token!= NULL) {
            int word_index = 0;

            for (int i = 0; i < num_words; i++) {
                if (strcmp(word_array[i].text, token) == 0) {
                    word_array[i].count++;
                    break;
                }
            }

            if (num_words >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            strcpy(word_array[num_words].text, token);
            word_array[num_words].count = 1;
            num_words++;

            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    print_word_counts(word_array, num_words);

    return 0;
}