//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100

typedef struct Word {
    char word[20];
    struct Word* next;
} Word;

Word* createWord(char* word) {
    Word* newWord = malloc(sizeof(Word));
    strcpy(newWord->word, word);
    newWord->next = NULL;
    return newWord;
}

void addWord(Word* head, char* word) {
    Word* newWord = createWord(word);
    if (head == NULL) {
        head = newWord;
    } else {
        head->next = newWord;
    }
}

int main() {
    Word* head = NULL;
    char text[] = "This text contains spam and ham.";
    char* words[] = {"spam", "ham", "eggs", "bacon", "sausage"};

    // Extract words from text
    for (int i = 0; i < strlen(text); i++) {
        char* word = strtok(text, " ");
        while (word) {
            addWord(head, word);
            word = strtok(NULL, " ");
        }
    }

    // Check if words are in the spam list
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i], head->word) == 0) {
            printf("%s is in the spam list.\n", words[i]);
        }
    }

    return 0;
}