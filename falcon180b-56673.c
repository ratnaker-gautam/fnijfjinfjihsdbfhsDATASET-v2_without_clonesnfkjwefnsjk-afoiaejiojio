//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

struct word_count {
    char word[MAX_WORD_SIZE];
    int count;
};

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_SIZE];
    struct word_count word_counts[1000];
    int num_words = 0;

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        int i = 0;
        while (i < strlen(line)) {
            char c = tolower(line[i]);
            if (isalpha(c)) {
                int j = 0;
                while (j < MAX_WORD_SIZE && isalpha(line[i + j])) {
                    line[i + j] = tolower(line[i + j]);
                    j++;
                }
                line[i + j] = '\0';
                if (j > 0) {
                    if (num_words >= 1000) {
                        printf("Error: too many words in file\n");
                        fclose(file);
                        return 1;
                    }
                    strcpy(word_counts[num_words].word, line + i);
                    word_counts[num_words].count = 1;
                    num_words++;
                }
            }
            i++;
        }
    }

    fclose(file);

    printf("Word counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}