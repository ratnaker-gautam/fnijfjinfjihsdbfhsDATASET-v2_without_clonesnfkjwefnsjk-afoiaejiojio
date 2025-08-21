//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_LENGTH 20

typedef struct {
    char *word;
    int length;
} Word;

Word words[MAX_WORDS];

void initWords() {
    FILE *f;
    char line[MAX_LENGTH];
    int i = 0;

    f = fopen("words.txt", "r");
    if (!f) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LENGTH, f)) {
        words[i].word = strdup(line);
        words[i++].length = strlen(line);
    }

    fclose(f);
}

void generateTheory(int numWords) {
    srand(time(NULL));
    for (int i = 0; i < numWords; i++) {
        int j = rand() % MAX_WORDS;
        printf("%s ", words[j].word);
    }
    printf("\n");
}

int main() {
    initWords();
    int numWords;

    printf("Enter the number of words in the conspiracy theory: ");
    scanf("%d", &numWords);

    if (numWords > MAX_WORDS) {
        printf("Error: too many words.\n");
        return 1;
    }

    if (numWords < 1) {
        printf("Error: not enough words.\n");
        return 1;
    }

    generateTheory(numWords);

    return 0;
}