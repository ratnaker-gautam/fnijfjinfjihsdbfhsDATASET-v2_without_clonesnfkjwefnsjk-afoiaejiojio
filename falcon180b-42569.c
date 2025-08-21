//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_SENTENCES 20
#define MAX_WORDS_PER_SENTENCE 10

struct sentence {
    char words[MAX_WORDS_PER_SENTENCE][MAX_WORDS];
    int num_words;
};

struct story {
    struct sentence sentences[MAX_SENTENCES];
    int num_sentences;
};

void generate_random_word(char* word) {
    const char* vowels = "aeiouAEIOU";
    const char* consonants = "bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ";
    char* ptr = word;
    int len = rand() % 5 + 2;
    for (int i = 0; i < len; i++) {
        *ptr++ = vowels[rand() % strlen(vowels)];
    }
    for (int i = 0; i < len - 2; i++) {
        *ptr++ = consonants[rand() % strlen(consonants)];
    }
    *ptr = '\0';
}

void generate_random_sentence(struct sentence* sentence) {
    for (int i = 0; i < MAX_WORDS_PER_SENTENCE; i++) {
        char word[MAX_WORDS];
        generate_random_word(word);
        strcpy(sentence->words[i], word);
    }
    sentence->num_words = rand() % MAX_WORDS_PER_SENTENCE + 1;
}

void generate_random_story(struct story* story) {
    for (int i = 0; i < MAX_SENTENCES; i++) {
        generate_random_sentence(&story->sentences[i]);
    }
    story->num_sentences = rand() % MAX_SENTENCES + 1;
}

void print_story(struct story* story) {
    printf("Once upon a time...\n\n");
    for (int i = 0; i < story->num_sentences; i++) {
        for (int j = 0; j < story->sentences[i].num_words; j++) {
            printf("%s ", story->sentences[i].words[j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    struct story story;
    generate_random_story(&story);
    print_story(&story);
    return 0;
}