//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char *word;
    int position;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int num_words;
} Sentence;

int main() {
    srand(time(NULL));
    int num_sentences = rand() % 10 + 1;
    Sentence sentences[num_sentences];
    for (int i = 0; i < num_sentences; i++) {
        sentences[i].num_words = rand() % 10 + 1;
        for (int j = 0; j < sentences[i].num_words; j++) {
            char word[MAX_WORD_LENGTH];
            int length = rand() % 10 + 1;
            for (int k = 0; k < length; k++) {
                char c = rand() % 26 + 'a';
                if (isupper(c)) {
                    c -= 'A' - 'a';
                }
                word[k] = c;
            }
            word[length] = '\0';
            sentences[i].words[j].word = strdup(word);
            sentences[i].words[j].position = j;
        }
    }
    int num_paragraphs = rand() % 10 + 1;
    for (int i = 0; i < num_paragraphs; i++) {
        int num_sentences_in_paragraph = rand() % 10 + 1;
        for (int j = 0; j < num_sentences_in_paragraph; j++) {
            printf("%s ", sentences[rand() % num_sentences].words[rand() % sentences[rand() % num_sentences].num_words].word);
        }
        printf("\n");
    }
    return 0;
}