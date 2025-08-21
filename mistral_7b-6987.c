//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char symbol;
    char translation[10];
} AlienSymbol;

AlienSymbol alienLanguage[26] = {
    {'A', "Glorp"},
    {'B', "Blargh"},
    {'C', "Zorg"},
    {'D', "Quux"},
    {'E', "Foo"},
    {'F', "Bar"},
    {'G', "Baz"},
    {'H', "Quux"},
    {'I', "Glorp"},
    {'J', "Blargh"},
    {'K', "Zorg"},
    {'L', "Quux"},
    {'M', "Foo"},
    {'N', "Bar"},
    {'O', "Baz"},
    {'P', "Quux"},
    {'Q', "Glorp"},
    {'R', "Blargh"},
    {'S', "Zorg"},
    {'T', "Quux"},
    {'U', "Foo"},
    {'V', "Bar"},
    {'W', "Baz"},
    {'X', "Quux"},
    {'Y', "Glorp"},
    {'Z', "Blargh"}
};

void translate(char *english) {
    int i, j;
    char c;
    for (i = 0; english[i] != '\0'; i++) {
        c = english[i];
        for (j = 0; j < 26; j++) {
            if (c == alienLanguage[j].symbol) {
                printf("%s ", alienLanguage[j].translation);
                break;
            }
        }
        if (j == 26) {
            printf("%c ", c);
        }
    }
    printf("\n");
}

int main() {
    char english[100];
    printf("Enter English sentence: ");
    fgets(english, sizeof(english), stdin);
    english[strcspn(english, "\n")] = '\0';
    translate(english);
    return 0;
}