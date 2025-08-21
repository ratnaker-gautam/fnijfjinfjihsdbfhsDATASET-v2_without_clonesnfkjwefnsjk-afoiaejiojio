//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <movie_review_file>\n", argv[0]);
        exit(1);
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        exit(1);
    }

    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;

    char line[1000];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char* word = strtok(line, ",.?!;:\"'");
        while (word!= NULL) {
            int len = strlen(word);
            if (len > MAX_WORD_LEN) {
                len = MAX_WORD_LEN;
            }
            strncpy(word_counts[num_words].word, word, len);
            word_counts[num_words].count = 1;
            num_words++;

            word = strtok(NULL, ",.?!;:\"'");
        }
    }

    fclose(file);

    printf("Movie Review Rating System\n");
    printf("----------------------------\n");

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}