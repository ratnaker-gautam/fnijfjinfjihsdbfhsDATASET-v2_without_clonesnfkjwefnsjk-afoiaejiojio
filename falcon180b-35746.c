//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 50
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int length;
} Word;

void generateWord(Word* word) {
    int length = rand() % MAX_WORD_LEN + 1;
    for (int i = 0; i < length; i++) {
        word->word[i] = rand() % 26 + 'a';
    }
    word->length = length;
}

int main() {
    srand(time(NULL));
    Word words[MAX_WORDS];
    for (int i = 0; i < MAX_WORDS; i++) {
        generateWord(&words[i]);
    }
    int numWords = rand() % MAX_WORDS + 1;
    printf("Type the following %d words as fast as you can:\n", numWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s ", words[i].word);
    }
    printf("\n");
    int startTime = clock();
    fflush(stdin);
    char input[MAX_WORD_LEN];
    int numChars = 0;
    while (numChars < words[0].length) {
        if (fgets(input, MAX_WORD_LEN, stdin) == NULL) {
            printf("Error: input too long\n");
            return 1;
        }
        for (int i = 0; i < strlen(input); i++) {
            if (input[i]!= words[0].word[i]) {
                printf("Incorrect.\n");
                return 1;
            }
        }
        numChars++;
        fflush(stdin);
    }
    int endTime = clock();
    double elapsedTime = (double)(endTime - startTime) / CLOCKS_PER_SEC;
    printf("You typed %d characters in %.2f seconds.\n", numChars, elapsedTime);
    return 0;
}