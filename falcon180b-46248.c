//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 30
#define MIN_WORD_LENGTH 3

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

typedef struct {
    Word words[MAX_SENTENCE_LENGTH];
    int num_words;
} Sentence;

int compare_words(const void *a, const void *b) {
    Word *word1 = (Word*)a;
    Word *word2 = (Word*)b;
    return strcmp(word1->word, word2->word);
}

void count_words(Sentence *sentence) {
    int i;
    for (i = 0; i < sentence->num_words; i++) {
        Word *word = &sentence->words[i];
        word->count++;
    }
}

void print_words(Sentence *sentence) {
    int i;
    for (i = 0; i < sentence->num_words; i++) {
        Word *word = &sentence->words[i];
        printf("%d: %s\n", word->count, word->word);
    }
}

void read_sentence(Sentence *sentence) {
    char buffer[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(buffer, MAX_SENTENCE_LENGTH, stdin);
    int length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    }
    char *token = strtok(buffer, " ");
    while (token!= NULL) {
        Word *word = &sentence->words[sentence->num_words];
        strncpy(word->word, token, MIN_WORD_LENGTH);
        word->word[MIN_WORD_LENGTH - 1] = '\0';
        word->count = 1;
        sentence->num_words++;
        token = strtok(NULL, " ");
    }
}

int main() {
    Sentence sentence;
    sentence.num_words = 0;
    read_sentence(&sentence);
    qsort(sentence.words, sentence.num_words, sizeof(Word), compare_words);
    count_words(&sentence);
    printf("Words in descending order of frequency:\n");
    print_words(&sentence);
    return 0;
}