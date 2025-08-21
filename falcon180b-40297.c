//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int length;
} Word;

Word words[MAX_SIZE];
int numWords = 0;

void init() {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error: could not open words.txt\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int length = strlen(line);
        if (length > 0 && line[length - 1] == '\n') {
            line[--length] = '\0';
        }

        words[numWords].word = strdup(line);
        words[numWords].length = length;
        numWords++;
    }

    fclose(file);
}

int compare(const void *a, const void *b) {
    Word *w1 = (Word *) a;
    Word *w2 = (Word *) b;
    return strcmp(w1->word, w2->word);
}

void search(char *query) {
    qsort(words, numWords, sizeof(Word), compare);

    int i = 0;
    while (i < numWords) {
        if (strncmp(query, words[i].word, strlen(query)) == 0) {
            printf("%s\n", words[i].word);
            i++;
        } else {
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    init();

    char query[MAX_WORD_LENGTH];
    printf("Enter your search query: ");
    scanf("%s", query);

    search(query);

    return 0;
}