//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORDS][50];
    int count[MAX_WORDS];
} WordCount;

void initWordCount(WordCount *wc) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        wc->word[i][0] = '\0';
        wc->count[i] = 0;
    }
}

void addWord(WordCount *wc, char *word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(wc->word[i], word) == 0) {
            wc->count[i]++;
            return;
        }
    }
    if (wc->count[MAX_WORDS - 1] == 0) {
        strcpy(wc->word[MAX_WORDS - 1], word);
        wc->count[MAX_WORDS - 1] = 1;
    }
}

void printWordCount(WordCount *wc) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (wc->word[i][0]!= '\0') {
            printf("%s: %d\n", wc->word[i], wc->count[i]);
        }
    }
}

int main() {
    char line[1000];
    char word[50];
    WordCount wc;
    initWordCount(&wc);
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        char *p = strtok(line, ",.?!;:-_\"'");
        while (p!= NULL) {
            if (isalpha(p[0])) {
                strcpy(word, p);
                addWord(&wc, word);
            }
            p = strtok(NULL, ",.?!;:-_\"'");
        }
    }
    printWordCount(&wc);
    return 0;
}