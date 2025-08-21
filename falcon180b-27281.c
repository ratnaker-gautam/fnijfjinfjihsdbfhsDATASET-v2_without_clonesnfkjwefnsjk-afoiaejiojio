//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MAX_WORDS_PER_SENTENCE 20

typedef struct {
    char word[MAX_SENTENCE_LENGTH];
    int word_count;
} Sentence;

typedef struct {
    Sentence sentence[MAX_SENTENCES];
    int sentence_count;
} Text;

void initialize_sentence(Sentence* sentence) {
    strcpy(sentence->word, "");
    sentence->word_count = 0;
}

void initialize_text(Text* text) {
    for (int i = 0; i < MAX_SENTENCES; i++) {
        initialize_sentence(&text->sentence[i]);
    }
    text->sentence_count = 0;
}

void add_word(Sentence* sentence, char* word) {
    if (sentence->word_count >= MAX_WORDS_PER_SENTENCE) {
        printf("Error: Sentence has reached maximum word count.\n");
        return;
    }
    strcat(sentence->word, word);
    strcat(sentence->word, " ");
    sentence->word_count++;
}

void add_sentence(Text* text, char* sentence) {
    if (text->sentence_count >= MAX_SENTENCES) {
        printf("Error: Text has reached maximum sentence count.\n");
        return;
    }
    strcpy(text->sentence[text->sentence_count].word, sentence);
    text->sentence_count++;
}

void print_sentence(Sentence* sentence) {
    printf("%s\n", sentence->word);
}

void print_text(Text* text) {
    for (int i = 0; i < text->sentence_count; i++) {
        print_sentence(&text->sentence[i]);
    }
}

int main() {
    Text text;
    initialize_text(&text);

    char input_buffer[MAX_SENTENCE_LENGTH];
    while (fgets(input_buffer, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        char* word = strtok(input_buffer, " ");
        while (word!= NULL) {
            add_word(&text.sentence[text.sentence_count - 1], word);
            word = strtok(NULL, " ");
        }
        add_sentence(&text, input_buffer);
    }

    print_text(&text);

    return 0;
}