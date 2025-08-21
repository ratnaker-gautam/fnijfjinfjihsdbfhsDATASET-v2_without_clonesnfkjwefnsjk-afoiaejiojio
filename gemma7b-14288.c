//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: innovative
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100

typedef struct Word {
    char *word;
    int frequency;
} Word;

Word **createWordList(char *text) {
    Word **words = malloc(MAX_WORDS * sizeof(Word));
    int i = 0;

    // Tokenize the text
    char *token = strtok(text, " ");

    // Loop over the tokens
    while (token) {
        Word *newWord = malloc(sizeof(Word));
        newWord->word = strdup(token);
        newWord->frequency = 1;

        words[i++] = newWord;
        token = strtok(NULL, " ");
    }

    return words;
}

int main() {
    char *text = "This text contains some spam words, such as free, buy, and offer. It also contains some legitimate words, such as apple, banana, and orange.";

    Word **words = createWordList(text);

    // Calculate the spam score for each word
    for (int i = 0; words[i] != NULL; i++) {
        if (words[i]->word[0] == 'f' || words[i]->word[0] == 'b' || words[i]->word[0] == 'o') {
            words[i]->frequency *= 2;
        }
    }

    // Print the words with their frequencies
    for (int i = 0; words[i] != NULL; i++) {
        printf("%s: %d\n", words[i]->word, words[i]->frequency);
    }

    return 0;
}