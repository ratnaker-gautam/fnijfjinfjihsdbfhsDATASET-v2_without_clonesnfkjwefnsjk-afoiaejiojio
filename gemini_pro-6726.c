//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct word {
    char* word;
    int count;
} word;

int compare_words(const void* a, const void* b) {
    word* wa = (word*)a;
    word* wb = (word*)b;
    return strcmp(wa->word, wb->word);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char buffer[1024];
    word words[MAX_WORDS];
    int num_words = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char* word = strtok(buffer, " ,;:.!?");
        while (word != NULL) {
            int found = 0;
            for (int i = 0; i < num_words; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                words[num_words].word = strdup(word);
                words[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, " ,;:.!?");
        }
    }

    fclose(file);

    qsort(words, num_words, sizeof(word), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
        free(words[i].word);
    }

    return EXIT_SUCCESS;
}