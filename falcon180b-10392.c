//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int i, j, num_words = 0;
    struct Word words[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        line[strcspn(line, "\n")] = '\0';
        i = 0;
        while ((j = strspn(line, " \t\r\n"))!= 0) {
            strncpy(word, line, j);
            word[j] = '\0';
            if (num_words >= MAX_WORDS) {
                printf("Too many words. Exiting...\n");
                exit(1);
            }
            if (strlen(word) > MAX_WORD_LENGTH) {
                printf("Word is too long. Exiting...\n");
                exit(1);
            }
            struct Word *w = &words[num_words];
            strcpy(w->word, word);
            w->count = 1;
            num_words++;
        }
    }

    fclose(file);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}