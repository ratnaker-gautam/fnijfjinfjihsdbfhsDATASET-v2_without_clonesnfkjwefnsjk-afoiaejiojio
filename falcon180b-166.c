//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *text;
    int length;
} Text;

Text *createText(char *str) {
    Text *text = (Text *) malloc(sizeof(Text));
    if (text == NULL) {
        printf("Error: Could not allocate memory for text.\n");
        exit(1);
    }
    text->text = strdup(str);
    text->length = strlen(str);
    return text;
}

void destroyText(Text *text) {
    free(text->text);
    free(text);
}

void printText(Text *text) {
    printf("%s\n", text->text);
}

int countWords(Text *text) {
    int count = 0;
    char *token = strtok(text->text, " ");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

char **tokenize(Text *text) {
    int count = countWords(text);
    char **tokens = (char **) malloc(count * sizeof(char *));
    if (tokens == NULL) {
        printf("Error: Could not allocate memory for tokens.\n");
        exit(1);
    }
    char *token = strtok(text->text, " ");
    int i = 0;
    while (token!= NULL) {
        tokens[i] = strdup(token);
        token = strtok(NULL, " ");
        i++;
    }
    return tokens;
}

void freeTokens(char **tokens, int count) {
    for (int i = 0; i < count; i++) {
        free(tokens[i]);
    }
    free(tokens);
}

int main() {
    char *input = "The quick brown fox jumps over the lazy dog. The dog wakes up and chases the fox. The fox outruns the dog and escapes into the forest. The end.";
    Text *text = createText(input);
    printText(text);

    int wordCount = countWords(text);
    printf("Word count: %d\n", wordCount);

    char **tokens = tokenize(text);
    for (int i = 0; i < wordCount; i++) {
        printf("%s ", tokens[i]);
    }
    printf("\n");

    freeTokens(tokens, wordCount);
    destroyText(text);

    return 0;
}