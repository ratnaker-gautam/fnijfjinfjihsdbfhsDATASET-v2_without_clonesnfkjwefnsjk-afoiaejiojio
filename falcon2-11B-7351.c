//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char word[100];
    char corrected[100];
} DictionaryEntry;

DictionaryEntry dictionary[] = {
    {"this", "that"},
    {"write", "right"},
    {"program", "programming"},
    {"spelling", "spelling checker"},
    {"source", "code source"},
    {"generate", "generate code"}
};

int main() {
    char input[100], *ptr;
    char word[100];
    int i, j;

    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);

    ptr = input;
    while (isspace(*ptr) || *ptr == '\n')
        ptr++;

    while (*ptr!= '\0') {
        word[0] = '\0';
        while (ptr < input + strlen(input) && isspace(*ptr) || *ptr == '\n')
            ptr++;

        for (i = 0; i < strlen(ptr); i++) {
            if (isalpha(ptr[i]))
                word[i] = tolower(ptr[i]);
            else
                word[i] = '\0';
        }

        word[strlen(word)] = '\0';

        for (j = 0; j < sizeof(dictionary) / sizeof(DictionaryEntry); j++) {
            if (strcmp(word, dictionary[j].word) == 0) {
                printf("Spell Check: %s\n", dictionary[j].corrected);
                break;
            }
        }

        ptr++;
    }

    printf("Press any key to continue...\n");
    getchar();

    return 0;
}