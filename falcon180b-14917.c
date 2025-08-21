//Falcon-180B DATASET v1.0 Category: Text processing ; Style: beginner-friendly
#include <stdio.h>
#include <ctype.h> // for isalpha()
#include <string.h> // for strcpy()

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

char words[MAX_WORDS][MAX_WORD_LENGTH]; // array to store words
int numWords = 0; // number of words found

void processWord(char word[]) {
    // convert word to lowercase
    for (int i = 0; i < strlen(word); i++) {
        word[i] = tolower(word[i]);
    }

    // remove non-alphabetic characters
    char newWord[MAX_WORD_LENGTH];
    int j = 0;
    for (int i = 0; i < strlen(word); i++) {
        if (isalpha(word[i])) {
            newWord[j] = word[i];
            j++;
        }
    }
    newWord[j] = '\0';

    // check if word is already in array
    for (int i = 0; i < numWords; i++) {
        if (strcmp(words[i], newWord) == 0) {
            return;
        }
    }

    // add word to array
    strcpy(words[numWords], newWord);
    numWords++;
}

int main() {
    FILE *file;
    char line[1000];
    file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            processWord(word);
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    // print words in alphabetical order
    for (int i = 0; i < numWords; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");

    return 0;
}