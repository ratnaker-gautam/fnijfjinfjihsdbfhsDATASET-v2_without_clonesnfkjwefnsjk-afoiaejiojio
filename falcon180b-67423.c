//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char word[MAX_SIZE];
    int length;
    int position;
} Word;

void printWords(Word words[], int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s - %d\n", words[i].word, words[i].position);
    }
}

int compare(const void *a, const void *b) {
    Word *w1 = (Word *)a;
    Word *w2 = (Word *)b;
    if (w1->length > w2->length) {
        return 1;
    } else if (w1->length < w2->length) {
        return -1;
    } else {
        return 0;
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_SIZE];
    char *word;
    Word words[MAX_SIZE];
    int numWords = 0;
    int position = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_SIZE, file)!= NULL) {
        word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            if (numWords == MAX_SIZE) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }
            strcpy(words[numWords].word, word);
            words[numWords].length = strlen(word);
            position = 0;
            while (position < numWords - 1) {
                if (words[position].length > words[position + 1].length) {
                    Word temp = words[position];
                    words[position] = words[position + 1];
                    words[position + 1] = temp;
                    position--;
                } else {
                    position++;
                }
            }
            numWords++;
            word = strtok(NULL, ",.!?;:");
        }
    }

    qsort(words, numWords, sizeof(Word), compare);

    printf("Words sorted by length:\n");
    printWords(words, numWords);

    return 0;
}