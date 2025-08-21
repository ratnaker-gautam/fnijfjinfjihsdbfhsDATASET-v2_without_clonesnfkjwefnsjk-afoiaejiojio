//Falcon-180B DATASET v1.0 Category: File handling ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000
#define MAX_WORD_SIZE 100

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_SIZE];
    char *token;
    WordCount *word_counts;
    int num_words;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    word_counts = (WordCount *) malloc(sizeof(WordCount) * 1000);
    if (word_counts == NULL) {
        printf("Error allocating memory.\n");
        fclose(file);
        return 1;
    }

    num_words = 0;
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        token = strtok(line, ",.?!;:\"'()[]{}<>");
        while (token!= NULL) {
            for (i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, token) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words == 1000) {
                    printf("Error: too many words.\n");
                    fclose(file);
                    free(word_counts);
                    return 1;
                }
                word_counts[num_words].word = strdup(token);
                word_counts[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, ",.?!;:\"'()[]{}<>");
        }
    }

    fclose(file);

    printf("Word counts:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    free(word_counts);
    return 0;
}