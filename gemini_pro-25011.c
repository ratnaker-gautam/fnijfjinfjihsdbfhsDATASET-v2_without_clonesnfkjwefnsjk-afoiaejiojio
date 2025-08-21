//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_SENTENCES 100

typedef struct {
    char *word;
    int score;
} Word;

typedef struct {
    Word *words[MAX_WORDS];
    int num_words;
} Dictionary;

typedef struct {
    char *sentence;
    int score;
} Sentence;

typedef struct {
    Sentence *sentences[MAX_SENTENCES];
    int num_sentences;
} Text;

Dictionary *dict;
Text *text;

void init_dict() {
    dict = malloc(sizeof(Dictionary));
    dict->num_words = 0;
}

void add_word(char *word, int score) {
    Word *new_word = malloc(sizeof(Word));
    new_word->word = word;
    new_word->score = score;
    dict->words[dict->num_words++] = new_word;
}

void init_text() {
    text = malloc(sizeof(Text));
    text->num_sentences = 0;
}

void add_sentence(char *sentence) {
    Sentence *new_sentence = malloc(sizeof(Sentence));
    new_sentence->sentence = sentence;
    new_sentence->score = 0;
    text->sentences[text->num_sentences++] = new_sentence;
}

int get_word_score(char *word) {
    for (int i = 0; i < dict->num_words; i++) {
        if (strcmp(dict->words[i]->word, word) == 0) {
            return dict->words[i]->score;
        }
    }
    return 0;
}

void analyze_text() {
    for (int i = 0; i < text->num_sentences; i++) {
        char *sentence = text->sentences[i]->sentence;
        char *word = strtok(sentence, " ");
        while (word != NULL) {
            text->sentences[i]->score += get_word_score(word);
            word = strtok(NULL, " ");
        }
    }
}

void print_results() {
    for (int i = 0; i < text->num_sentences; i++) {
        printf("Sentence %d: %s\n", i + 1, text->sentences[i]->sentence);
        printf("Score: %d\n", text->sentences[i]->score);
        printf("\n");
    }
}

int main() {
    init_dict();
    add_word("good", 1);
    add_word("bad", -1);
    add_word("happy", 2);
    add_word("sad", -2);

    init_text();
    add_sentence("I am feeling good today.");
    add_sentence("I am feeling bad today.");
    add_sentence("I am feeling happy today.");
    add_sentence("I am feeling sad today.");

    analyze_text();
    print_results();

    return 0;
}