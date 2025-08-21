//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_PARAGRAPH_LENGTH 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

typedef struct {
    Word words[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    Sentence sentences[MAX_PARAGRAPH_LENGTH];
    int length;
} Paragraph;

void trim(char *str) {
    int i = 0;
    while (isspace(str[i])) {
        i++;
    }
    int j = strlen(str) - 1;
    while (isspace(str[j])) {
        j--;
    }
    str[j] = '\0';
    strcpy(str, &str[i]);
}

int is_sentence_end(char c) {
    return c == '.' || c == '?' || c == '!';
}

int is_paragraph_end(char c) {
    return c == '\n' || c == '\r';
}

void add_word(Sentence *sentence, char *word) {
    if (sentence->length >= MAX_SENTENCE_LENGTH) {
        printf("Error: sentence too long\n");
        exit(1);
    }
    Word w;
    strcpy(w.word, word);
    w.length = strlen(word);
    sentence->words[sentence->length++] = w;
}

void add_sentence(Paragraph *paragraph, char *sentence) {
    if (paragraph->length >= MAX_PARAGRAPH_LENGTH) {
        printf("Error: paragraph too long\n");
        exit(1);
    }
    Sentence s;
    strcpy(s.words[0].word, sentence);
    s.words[0].length = strlen(sentence);
    s.length = 1;
    paragraph->sentences[paragraph->length++] = s;
}

void read_paragraph(FILE *file, Paragraph *paragraph) {
    char sentence[MAX_SENTENCE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int in_sentence = 0;
    while (fgets(sentence, MAX_SENTENCE_LENGTH, file)) {
        if (is_paragraph_end(sentence[0])) {
            if (in_sentence) {
                add_sentence(paragraph, sentence);
            }
            break;
        }
        if (is_sentence_end(sentence[0])) {
            if (in_sentence) {
                add_sentence(paragraph, sentence);
            }
            in_sentence = 0;
        } else {
            if (!in_sentence) {
                add_sentence(paragraph, sentence);
                in_sentence = 1;
            }
        }
    }
}

void print_paragraph(Paragraph *paragraph) {
    for (int i = 0; i < paragraph->length; i++) {
        for (int j = 0; j < paragraph->sentences[i].length; j++) {
            printf("%s ", paragraph->sentences[i].words[j].word);
        }
        printf("\n");
    }
}

int main() {
    FILE *file;
    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file\n");
        exit(1);
    }
    Paragraph paragraph;
    read_paragraph(file, &paragraph);
    fclose(file);
    print_paragraph(&paragraph);
    return 0;
}