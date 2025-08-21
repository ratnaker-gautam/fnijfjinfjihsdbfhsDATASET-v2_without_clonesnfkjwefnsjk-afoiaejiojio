//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define C_WORD_LENGTH 3

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int countCWords(char *str, int *count) {
    char word[C_WORD_LENGTH + 1];
    int index = 0;
    int wordLength;

    *count = 0;
    toLowerCase(str);

    for (int i = 0; str[i]; i++) {
        if (isspace(str[i])) {
            if (index > 0) {
                wordLength = index;
                if (strncmp(word, "cw", wordLength) == 0) {
                    (*count)++;
                }
                index = 0;
            }
        } else {
            word[index++] = str[i];
            if (index >= C_WORD_LENGTH) {
                index--;
            }
        }
    }

    if (index > 0 && strncmp(word, "cw", index) == 0) {
        (*count)++;
    }

    return 0;
}

int main() {
    char input[1024];
    int cWordCount = 0;

    printf("Enter text: ");
    fgets(input, sizeof(input), stdin);

    countCWords(input, &cWordCount);

    printf("Number of C words: %d\n", cWordCount);

    return 0;
}