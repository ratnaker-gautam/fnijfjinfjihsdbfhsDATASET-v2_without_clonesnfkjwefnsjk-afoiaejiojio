//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

int compare(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LEN];
    int i, j, k, len;
    Word words[MAX_WORDS];

    for (i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        len = strlen(line);
        for (i = 0; i < len; i++) {
            if (isalpha(line[i])) {
                j = i;
                while (j < len && isalpha(line[j])) {
                    j++;
                }
                len = j - i;
                if (len > MAX_WORD_LEN - 1) {
                    len = MAX_WORD_LEN - 1;
                }
                strncpy(word, &line[i], len);
                word[len] = '\0';
                for (k = 0; k < strlen(word); k++) {
                    word[k] = tolower(word[k]);
                }
                if (strcmp(word, "")!= 0) {
                    for (j = 0; j < i; j++) {
                        if (isalpha(line[j])) {
                            words[hash(word) % MAX_WORDS].count++;
                            break;
                        }
                    }
                }
            }
        }
    }

    fclose(file);

    qsort(words, MAX_WORDS, sizeof(Word), compare);

    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}

int hash(char *word) {
    int sum = 0;
    int i;

    for (i = 0; i < strlen(word); i++) {
        sum += word[i];
    }

    return sum % MAX_WORDS;
}