//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char symbol;
    char* translation;
} AlienSymbol;

AlienSymbol alienDictionary[] = {
    {'Z', "Hello"},
    {'X', "Earthling"},
    {'Y', "How"},
    {'A', "are"},
    {'B', "you"},
    {'C', "feeling"},
    {'D', "today"},
    {'E', "I"},
    {'F', "am"},
    {'G', "fine"},
    {'H', "thank"},
    {'I', "you"},
    {'J', "for"},
    {'K', "asking"},
    {'L', "me"},
    {'M', "this"},
    {'N', "question"},
    {'O', "or"},
    {'P', "perhaps"},
    {'Q', "another"},
    {'R', "one"},
    {'S', "is"},
    {'T', "on"},
    {'U', "your"},
    {'V', "mind"},
    {'W', "is"},
    {'V', "it"},
    {'X', "a"},
    {'Y', "good"},
    {'Z', "question"},
    {'0', "?"},
    {'1', "!"},
    {'2', "!"},
    {'3', "!"},
    {'4', "!"},
    {'5', "!"},
    {'6', "!"},
    {'7', "!"},
    {'8', "!"},
    {'9', "!"}
};

int main() {
    char input[100];
    int i, j;
    int len;

    printf("Alien Translator:\n");
    printf("Enter a sentence in English: ");
    fgets(input, sizeof(input), stdin);
    len = strlen(input);

    for (i = 0; i < len; i++) {
        if (isalpha(input[i])) {
            input[i] = toupper(input[i]);
        }
    }

    for (i = 0; i < len; i++) {
        for (j = 0; j < sizeof(alienDictionary) / sizeof(AlienSymbol); j++) {
            if (input[i] == alienDictionary[j].symbol) {
                printf("%s ", alienDictionary[j].translation);
                break;
            }
        }

        if (j == sizeof(alienDictionary) / sizeof(AlienSymbol)) {
            printf("%c ", input[i]);
        }
    }

    printf("\n");

    return 0;
}