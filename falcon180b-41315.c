//Falcon-180B DATASET v1.0 Category: Game ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

char words[MAX_WORDS][MAX_WORD_LENGTH];
int numWords;

void generateWords() {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open words file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        strcpy(words[numWords], line);
        numWords++;
    }

    fclose(file);
}

void scrambleWords() {
    for (int i = 0; i < numWords; i++) {
        int j = rand() % numWords;
        char temp[MAX_WORD_LENGTH];
        strcpy(temp, words[i]);
        strcpy(words[i], words[j]);
        strcpy(words[j], temp);
    }
}

void printWords() {
    for (int i = 0; i < numWords; i++) {
        printf("%s\n", words[i]);
    }
}

int main() {
    srand(time(NULL));
    generateWords();
    scrambleWords();
    printWords();

    return 0;
}