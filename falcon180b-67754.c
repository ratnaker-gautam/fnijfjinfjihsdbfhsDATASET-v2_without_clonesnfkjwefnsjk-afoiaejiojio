//Falcon-180B DATASET v1.0 Category: Recursive ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

char words[MAX_WORDS][MAX_WORD_LENGTH];
int numWords;

void generatePoem(int index, int length) {
    if (index == length) {
        printf("%s\n", words[numWords - 1]);
        return;
    }
    int i;
    for (i = 0; i < numWords; i++) {
        if (index == 0 && words[i][0] == 'a') {
            strcpy(words[numWords - 1], words[i]);
            generatePoem(index + 1, length);
            return;
        }
        if (index == length - 1 && words[i][0] =='s') {
            strcpy(words[numWords - 1], words[i]);
            generatePoem(index + 1, length);
            return;
        }
    }
}

void addWord(char* word) {
    if (numWords >= MAX_WORDS) {
        printf("Error: too many words\n");
        return;
    }
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            printf("Error: word contains non-letter characters\n");
            return;
        }
    }
    strcpy(words[numWords], word);
    numWords++;
}

int main() {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        char word[MAX_WORD_LENGTH];
        int length = rand() % (MAX_WORD_LENGTH + 1);
        int j;
        for (j = 0; j < length; j++) {
            word[j] = rand() % 26 + 'a';
        }
        word[length] = '\0';
        addWord(word);
    }
    printf("Enter the desired length of the poem: ");
    int length;
    scanf("%d", &length);
    generatePoem(0, length);
    return 0;
}