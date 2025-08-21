//Falcon-180B DATASET v1.0 Category: Text processing ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

struct word {
    char *text;
    int length;
};

struct sentence {
    int num_words;
    struct word *words;
};

struct sentence *create_sentence(const char *text) {
    struct sentence *sentence = malloc(sizeof(struct sentence));
    if (sentence == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for sentence.\n");
        exit(1);
    }
    sentence->num_words = 0;
    sentence->words = NULL;
    char *word_text = strtok(text, ",.?!;:");
    while (word_text!= NULL) {
        int word_length = strlen(word_text);
        if (word_length > MAX_WORD_LENGTH) {
            fprintf(stderr, "Error: Word exceeds maximum length of %d characters.\n", MAX_WORD_LENGTH);
            exit(1);
        }
        struct word *word = malloc(sizeof(struct word));
        if (word == NULL) {
            fprintf(stderr, "Error: Failed to allocate memory for word.\n");
            exit(1);
        }
        word->text = malloc(word_length + 1);
        if (word->text == NULL) {
            fprintf(stderr, "Error: Failed to allocate memory for word text.\n");
            exit(1);
        }
        strcpy(word->text, word_text);
        word->length = word_length;
        sentence->num_words++;
        sentence->words = realloc(sentence->words, sizeof(struct word) * sentence->num_words);
        if (sentence->words == NULL) {
            fprintf(stderr, "Error: Failed to reallocate memory for sentence words.\n");
            exit(1);
        }
        sentence->words[sentence->num_words - 1] = *word;
        word_text = strtok(NULL, ",.?!;:");
    }
    return sentence;
}

void print_sentence(const struct sentence *sentence) {
    for (int i = 0; i < sentence->num_words; i++) {
        printf("%s ", sentence->words[i].text);
    }
    printf("\n");
}

void destroy_sentence(struct sentence *sentence) {
    for (int i = 0; i < sentence->num_words; i++) {
        free(sentence->words[i].text);
    }
    free(sentence->words);
    free(sentence);
}

int main() {
    const char *input_text = "The quick brown fox jumps over the lazy dog. ";
    struct sentence *sentence = create_sentence(input_text);
    print_sentence(sentence);
    destroy_sentence(sentence);
    return 0;
}