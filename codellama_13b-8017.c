//Code Llama-13B DATASET v1.0 Category: Spell checking ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

int main() {
    char sentence[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    char correct[MAX_WORD_LENGTH];
    int i, j, k;

    printf("Enter a sentence: ");
    fgets(sentence, MAX_WORD_LENGTH, stdin);

    for (i = 0; i < strlen(sentence); i++) {
        if (isalpha(sentence[i])) {
            j = 0;
            while (isalpha(sentence[i + j])) {
                word[j] = sentence[i + j];
                j++;
            }
            word[j] = '\0';

            if (isCorrect(word, correct)) {
                printf("%s ", correct);
            } else {
                printf("%s ", word);
            }

            i += j - 1;
        } else {
            printf("%c", sentence[i]);
        }
    }

    return 0;
}

int isCorrect(char *word, char *correct) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        correct[i] = tolower(word[i]);
    }
    correct[i] = '\0';

    if (strcmp(correct, "hello") == 0) {
        return 1;
    }

    return 0;
}