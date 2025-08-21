//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int is_correct;
} Word;

typedef struct {
    char *text;
    int text_length;
    Word words[MAX_WORDS];
    int num_words;
} Text;

void *check_word(void *arg) {
    Word *word = arg;
    int i = 0;
    while (i < strlen(word->word)) {
        if (!isalpha(word->word[i])) {
            word->is_correct = 0;
            break;
        }
        i++;
    }
    if (i == strlen(word->word)) {
        word->is_correct = 1;
    }
    return NULL;
}

void add_word(Text *text, char *word) {
    int i = 0;
    while (i < text->num_words && strcmp(text->words[i].word, word)!= 0) {
        i++;
    }
    if (i == text->num_words) {
        strcpy(text->words[i].word, word);
        text->num_words++;
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *token;
    Text text;

    file = fopen("text.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    text.text = malloc(MAX_WORD_LENGTH);
    if (text.text == NULL) {
        printf("Error allocating memory.\n");
        exit(1);
    }

    text.text_length = 0;
    text.num_words = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            add_word(&text, token);
            token = strtok(NULL, " ");
        }
        text.text_length += strlen(line);
    }

    fclose(file);

    pthread_t threads[MAX_THREADS];
    int i;
    for (i = 0; i < text.num_words; i++) {
        pthread_create(&threads[i], NULL, check_word, &text.words[i]);
    }

    for (i = 0; i < text.num_words; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Spell checking complete.\n");

    free(text.text);
    return 0;
}