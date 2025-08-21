//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: intelligent
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 10

typedef struct Word {
    char word[20];
    int frequency;
} Word;

Word words[MAX_WORDS];

void initializeWords() {
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].word[0] = '\0';
        words[i].frequency = 0;
    }
}

void addWord(char *word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].frequency++;
            return;
        }
    }

    Word newWord;
    strcpy(newWord.word, word);
    newWord.frequency = 1;
    words[MAX_WORDS - 1] = newWord;
}

int main() {
    initializeWords();

    char text[] = "This is a sample text for typing speed test. It is a long text that should take some time to type. The text includes many common words and phrases. It also includes some uncommon words to test the accuracy of the typist.";

    char *wordPtr = text;

    clock_t start, end;
    start = clock();

    while (wordPtr && *wordPtr) {
        addWord(wordPtr);
        wordPtr++;
    }

    end = clock();

    int timeTaken = (end - start) / CLOCKS_PER_SEC;

    printf("Total words typed: %d\n", words[0].frequency);
    printf("Time taken: %d seconds\n", timeTaken);

    return 0;
}