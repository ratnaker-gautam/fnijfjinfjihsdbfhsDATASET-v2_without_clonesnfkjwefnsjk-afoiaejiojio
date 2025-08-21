//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct word_count {
    char word[50];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *file;
    char line[100];
    char *token;
    struct word_count *word_count_table;
    int num_words = 0, i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    word_count_table = (struct word_count *)malloc(100 * sizeof(struct word_count));

    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (strlen(token) > 0) {
                for (i = 0; i < num_words; i++) {
                    if (strcmp(token, word_count_table[i].word) == 0) {
                        word_count_table[i].count++;
                        break;
                    }
                }
                if (i == num_words) {
                    strcpy(word_count_table[num_words].word, token);
                    word_count_table[num_words].count = 1;
                    num_words++;
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Word\tCount\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_count_table[i].word, word_count_table[i].count);
    }

    free(word_count_table);

    return 0;
}