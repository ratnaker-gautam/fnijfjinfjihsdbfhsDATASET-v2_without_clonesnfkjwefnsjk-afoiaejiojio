//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 20

struct Word {
    char word[MAX_WORD_LEN];
    int count;
};

int main() {
    FILE *file;
    char line[100];
    char word[MAX_WORD_LEN];
    int i, j, k, found;
    struct Word words[MAX_WORDS];

    memset(words, 0, sizeof(words));

    file = fopen("text.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        i = 0;
        j = 0;
        while (line[i]!= '\0' && j < MAX_WORDS) {
            if (isalpha(line[i])) {
                k = 0;
                while (isalpha(line[i]) && k < MAX_WORD_LEN) {
                    word[k] = tolower(line[i]);
                    i++;
                    k++;
                }
                word[k] = '\0';
                found = 0;
                for (k = 0; k < j; k++) {
                    if (strcmp(words[k].word, word) == 0) {
                        words[k].count++;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    strcpy(words[j].word, word);
                    words[j].count = 1;
                    j++;
                }
            } else {
                i++;
            }
        }
    }

    fclose(file);

    printf("Word\tCount\n");
    for (i = 0; i < j; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}