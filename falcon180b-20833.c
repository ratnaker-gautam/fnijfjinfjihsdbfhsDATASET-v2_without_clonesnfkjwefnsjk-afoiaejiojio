//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000 // maximum number of words in the dictionary
#define MAX_WORD_LENGTH 20 // maximum length of a word

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct word dictionary[MAX_WORDS]; // the dictionary
int num_words = 0; // number of words in the dictionary

void init_dictionary() {
    strcpy(dictionary[num_words].word, "love");
    dictionary[num_words].count = 1;
    num_words++;
}

void add_word(char *word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(dictionary[i].word, word) == 0) {
            dictionary[i].count++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        printf("Dictionary is full! ");
        exit(1);
    }
    strcpy(dictionary[num_words].word, word);
    dictionary[num_words].count = 1;
    num_words++;
}

void spell_check(char *text) {
    int i, j, k, len;
    char word[MAX_WORD_LENGTH];
    int found = 0;

    // tokenize the text into words
    for (i = 0; text[i]!= '\0'; i++) {
        if (isspace(text[i])) {
            len = i - k;
            if (len > 0) {
                word[len] = '\0';
                for (j = 0; j < num_words; j++) {
                    if (strcmp(dictionary[j].word, word) == 0) {
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("%s is not in the dictionary. ", word);
                }
                found = 0;
            }
            k = i + 1;
        }
    }
}

int main() {
    init_dictionary();
    add_word("romance");
    add_word("passion");
    add_word("devotion");
    add_word("affection");
    add_word("adore");
    add_word("darling");
    add_word("beloved");
    add_word("sweetheart");
    add_word("honey");
    add_word("sugar");

    char text[] = "My darling, I adore you with all my heart and soul. "
                  "Our romance is filled with passion and devotion. "
                  "You are my beloved, my sweetheart, my honey, my sugar. ";

    spell_check(text);

    return 0;
}