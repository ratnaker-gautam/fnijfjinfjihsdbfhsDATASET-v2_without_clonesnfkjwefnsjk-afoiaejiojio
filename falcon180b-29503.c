//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_PARAGRAPH_LENGTH 10000

typedef struct {
    char *text;
    int length;
} String;

typedef struct {
    String *sentences;
    int num_sentences;
} Paragraph;

Paragraph *read_ebook(FILE *file) {
    Paragraph *paragraph = malloc(sizeof(Paragraph));
    String *sentence = malloc(sizeof(String));
    char ch;

    paragraph->sentences = NULL;
    paragraph->num_sentences = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (ch == '.') {
            if (sentence->length > 0) {
                add_sentence(paragraph, sentence);
                clear_string(sentence);
            }
        } else if (ch == '\n') {
            if (sentence->length > 0) {
                add_sentence(paragraph, sentence);
                clear_string(sentence);
            }
        } else if (isalpha(ch)) {
            add_char(sentence, tolower(ch));
        }
    }

    if (sentence->length > 0) {
        add_sentence(paragraph, sentence);
        clear_string(sentence);
    }

    return paragraph;
}

void add_char(String *string, char ch) {
    if (string->length >= MAX_WORD_LENGTH) {
        fprintf(stderr, "Error: Word is too long.\n");
        exit(1);
    }

    string->text = realloc(string->text, string->length + 2);
    string->text[string->length] = ch;
    string->text[string->length + 1] = '\0';
    string->length++;
}

void add_sentence(Paragraph *paragraph, String *sentence) {
    if (paragraph->num_sentences >= MAX_SENTENCE_LENGTH) {
        fprintf(stderr, "Error: Sentence is too long.\n");
        exit(1);
    }

    paragraph->sentences = realloc(paragraph->sentences, sizeof(String) * (paragraph->num_sentences + 1));
    paragraph->sentences[paragraph->num_sentences] = *sentence;
    paragraph->num_sentences++;
}

void clear_string(String *string) {
    free(string->text);
    string->text = NULL;
    string->length = 0;
}

void print_paragraph(Paragraph *paragraph) {
    for (int i = 0; i < paragraph->num_sentences; i++) {
        printf("%s\n", paragraph->sentences[i].text);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <ebook>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file.\n");
        return 1;
    }

    Paragraph *paragraph = read_ebook(file);
    print_paragraph(paragraph);

    fclose(file);
    free(paragraph->sentences);
    free(paragraph);

    return 0;
}