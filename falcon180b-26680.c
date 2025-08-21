//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 200

struct word_t {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct sentence_t {
    char text[MAX_SENTENCE_LENGTH];
    int num_words;
    struct word_t words[MAX_WORDS];
};

void add_word(struct sentence_t* sentence, char* word) {
    int i;
    for (i = 0; i < sentence->num_words; i++) {
        if (strcmp(sentence->words[i].word, word) == 0) {
            sentence->words[i].count++;
            return;
        }
    }
    if (sentence->num_words >= MAX_WORDS) {
        printf("Error: Too many words!\n");
        exit(1);
    }
    strcpy(sentence->words[sentence->num_words].word, word);
    sentence->words[sentence->num_words].count = 1;
    sentence->num_words++;
}

void print_sentence(struct sentence_t* sentence) {
    int i;
    printf("Sentence: %s\n", sentence->text);
    printf("Number of words: %d\n", sentence->num_words);
    for (i = 0; i < sentence->num_words; i++) {
        printf("Word %d: %s (%d)\n", i+1, sentence->words[i].word, sentence->words[i].count);
    }
}

int main() {
    char input[MAX_SENTENCE_LENGTH];
    struct sentence_t sentence;
    int i;

    printf("Enter a sentence:\n");
    fgets(input, MAX_SENTENCE_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // remove newline character
    strcpy(sentence.text, input);

    sentence.num_words = 0;
    for (i = 0; i < strlen(sentence.text); i++) {
        if (isalpha(sentence.text[i])) {
            char word[MAX_WORD_LENGTH];
            int j = 0;
            while (isalpha(sentence.text[i])) {
                word[j++] = tolower(sentence.text[i]);
                i++;
                if (i >= strlen(sentence.text)) {
                    break;
                }
            }
            word[j] = '\0';
            add_word(&sentence, word);
        }
    }

    print_sentence(&sentence);

    return 0;
}