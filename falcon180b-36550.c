//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct {
    char word[50];
    int count;
} Word;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1000];
    int i = 0, j = 0, k = 0;
    Word words[MAX_WORDS] = { { "", 0 } };

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            if (strlen(token) > 0 && strlen(token) <= 50) {
                for (int l = 0; l < i; l++) {
                    if (strcmp(words[l].word, token) == 0) {
                        words[l].count++;
                        break;
                    }
                }

                if (j < MAX_WORDS) {
                    strcpy(words[j].word, token);
                    words[j].count = 1;
                    j++;
                }
            }

            token = strtok(NULL, ",.?!;:");
        }

        i = j;
        j = 0;
    }

    fclose(file);

    printf("Total words: %d\n", k);

    for (int l = 0; l < i; l++) {
        printf("%s: %d\n", words[l].word, words[l].count);
    }

    return 0;
}