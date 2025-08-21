//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_SENTENCES 100

struct word {
    char* str;
    int score;
};

struct sentence {
    char* str;
    int score;
};

struct lexicon {
    struct word words[MAX_WORDS];
    int num_words;
};

struct sentence_list {
    struct sentence sentences[MAX_SENTENCES];
    int num_sentences;
};

struct lexicon* load_lexicon(const char* filename) {
    struct lexicon* lex = malloc(sizeof(struct lexicon));
    if (!lex) {
        return NULL;
    }
    FILE* fp = fopen(filename, "r");
    if (!fp) {
        free(lex);
        return NULL;
    }
    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        char* word = strtok(line, " ");
        char* score = strtok(NULL, " ");
        if (word && score) {
            int len = strlen(word);
            lex->words[lex->num_words].str = malloc(len + 1);
            strcpy(lex->words[lex->num_words].str, word);
            lex->words[lex->num_words].score = atoi(score);
            lex->num_words++;
        }
    }
    fclose(fp);
    return lex;
}

void free_lexicon(struct lexicon* lex) {
    for (int i = 0; i < lex->num_words; i++) {
        free(lex->words[i].str);
    }
    free(lex);
}

struct sentence_list* tokenize_sentences(const char* text) {
    struct sentence_list* sentences = malloc(sizeof(struct sentence_list));
    if (!sentences) {
        return NULL;
    }
    char* start = text;
    char* end;
    while ((end = strchr(start, '.')) || (end = strchr(start, '!')) || (end = strchr(start, '?')) || (end = strchr(start, '\n'))) {
        int len = end - start;
        sentences->sentences[sentences->num_sentences].str = malloc(len + 1);
        strncpy(sentences->sentences[sentences->num_sentences].str, start, len);
        sentences->sentences[sentences->num_sentences].str[len] = '\0';
        sentences->num_sentences++;
        start = end + 1;
    }
    return sentences;
}

void free_sentences(struct sentence_list* sentences) {
    for (int i = 0; i < sentences->num_sentences; i++) {
        free(sentences->sentences[i].str);
    }
    free(sentences);
}

int analyze_sentence(struct lexicon* lex, char* sentence) {
    int score = 0;
    char* word = strtok(sentence, " ");
    while (word) {
        for (int i = 0; i < lex->num_words; i++) {
            if (!strcmp(lex->words[i].str, word)) {
                score += lex->words[i].score;
            }
        }
        word = strtok(NULL, " ");
    }
    return score;
}

void analyze_sentences(struct lexicon* lex, struct sentence_list* sentences) {
    for (int i = 0; i < sentences->num_sentences; i++) {
        sentences->sentences[i].score = analyze_sentence(lex, sentences->sentences[i].str);
    }
}

int main(int argc, char** argv) {
    if (argc < 3) {
        printf("Usage: %s lexicon.txt text.txt\n", argv[0]);
        return 1;
    }
    struct lexicon* lex = load_lexicon(argv[1]);
    if (!lex) {
        printf("Error loading lexicon.\n");
        return 1;
    }
    char* text = NULL;
    long len = 0;
    FILE* fp = fopen(argv[2], "r");
    if (!fp) {
        printf("Error opening text file.\n");
        free_lexicon(lex);
        return 1;
    }
    fseek(fp, 0, SEEK_END);
    len = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    text = malloc(len + 1);
    fread(text, 1, len, fp);
    fclose(fp);
    struct sentence_list* sentences = tokenize_sentences(text);
    if (!sentences) {
        printf("Error tokenizing sentences.\n");
        free_lexicon(lex);
        return 1;
    }
    analyze_sentences(lex, sentences);
    for (int i = 0; i < sentences->num_sentences; i++) {
        printf("%s: %d\n", sentences->sentences[i].str, sentences->sentences[i].score);
    }
    free_sentences(sentences);
    free_lexicon(lex);
    return 0;
}