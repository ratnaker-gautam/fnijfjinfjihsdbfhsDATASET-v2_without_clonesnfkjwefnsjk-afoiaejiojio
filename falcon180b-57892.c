//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Romeo and Juliet
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 100

struct word_count {
    char word[MAX_WORDS][100];
    int count[MAX_WORDS];
};

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1000];
    struct word_count counts;
    int i, j, k, word_count = 0;

    if (argc!= 2) {
        printf("Usage:./word_count <filename>\n");
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isspace(line[i])) {
                line[i] = '\0';
            }
        }

        for (j = 0; j < strlen(line); j++) {
            if (isalpha(line[j])) {
                for (k = 0; k < strlen(line); k++) {
                    if (!isalpha(line[k])) {
                        line[k] = '\0';
                        break;
                    }
                }
                strcpy(counts.word[word_count], line);
                counts.count[word_count]++;
                word_count++;
                break;
            }
        }
    }

    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", counts.word[i], counts.count[i]);
    }

    fclose(file);

    return 0;
}