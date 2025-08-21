//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Token types
enum TokenType {
    WORD,
    PUNCTUATION,
    NEWLINE
};

// Token structure
struct Token {
    enum TokenType type;
    char *value;
};

// Tokenizer function
struct Token *tokenize(char *text) {
    int length = strlen(text);
    struct Token *tokens = malloc(sizeof(struct Token) * length);
    int i, j;
    for (i = 0, j = 0; i < length; i++) {
        if (isalnum(text[i])) {
            tokens[j].type = WORD;
            tokens[j].value = malloc(sizeof(char) * (i - j + 1));
            strncpy(tokens[j].value, text + j, i - j);
            tokens[j].value[i - j] = '\0';
            j = i + 1;
        } else if (ispunct(text[i])) {
            tokens[j].type = PUNCTUATION;
            tokens[j].value = malloc(sizeof(char) * 2);
            snprintf(tokens[j].value, 2, "%c", text[i]);
            j++;
        } else if (text[i] == '\n') {
            tokens[j].type = NEWLINE;
            tokens[j].value = malloc(sizeof(char) * 2);
            snprintf(tokens[j].value, 2, "\n");
            j++;
        }
    }
    tokens[j].type = -1;
    return tokens;
}

// Sentence splitter function
char **splitSentences(struct Token *tokens) {
    int length = 0;
    for (int i = 0; tokens[i].type != -1; i++) {
        if (tokens[i].type == PUNCTUATION && strchr("?!.", tokens[i].value[0])) {
            length++;
        }
    }
    char **sentences = malloc(sizeof(char *) * (length + 1));
    int i, j, k;
    for (i = 0, j = 0, k = 0; tokens[i].type != -1; i++) {
        if (tokens[i].type == PUNCTUATION && strchr("?!.", tokens[i].value[0])) {
            sentences[j] = malloc(sizeof(char) * (i - k + 1));
            strncpy(sentences[j], tokens + k, i - k);
            sentences[j][i - k] = '\0';
            j++;
            k = i + 1;
        }
    }
    sentences[j] = NULL;
    return sentences;
}

// Summary generator function
char *summarize(char **sentences, int numSentences) {
    int length = 0;
    for (int i = 0; i < numSentences; i++) {
        length += strlen(sentences[i]);
    }
    char *summary = malloc(sizeof(char) * (length + 1));
    int i, j;
    for (i = 0, j = 0; i < numSentences; i++) {
        strcat(summary, sentences[i]);
        if (i < numSentences - 1) {
            strcat(summary, " ");
        }
    }
    summary[j] = '\0';
    return summary;
}

// Main function
int main() {
    char *text = "The quick brown fox jumped over the lazy dog. The dog was sleeping under the tree. The fox was hungry and the dog was tired.";
    struct Token *tokens = tokenize(text);
    char **sentences = splitSentences(tokens);
    char *summary = summarize(sentences, 2);
    printf("%s", summary);
    return 0;
}