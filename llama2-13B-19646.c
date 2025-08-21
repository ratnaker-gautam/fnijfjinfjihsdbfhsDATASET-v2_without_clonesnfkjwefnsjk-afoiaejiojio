//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define DICTIONARY_SIZE 1000

typedef struct {
    char *word;
    int count;
} dict_t;

dict_t *dict;

void init_dict(void) {
    dict = calloc(DICTIONARY_SIZE, sizeof(dict_t));
    char *file = "words.txt";
    int fd = open(file, O_RDONLY);
    char buffer[4096];
    while (read(fd, buffer, sizeof(buffer)) > 0) {
        char *word = strtok(buffer, " ");
        while (word != NULL) {
            int len = strlen(word);
            if (len > MAX_WORD_LENGTH) {
                word[MAX_WORD_LENGTH] = '\0';
            }
            dict_t *entry = calloc(1, sizeof(dict_t));
            entry->word = word;
            entry->count = 1;
            dict = realloc(dict, (dict->count + 1) * sizeof(dict_t));
            dict[dict->count++] = *entry;
            word = strtok(NULL, " ");
        }
    }
    close(fd);
}

void highlight_word(char *word) {
    int i = 0;
    while (word[i] != '\0') {
        if (word[i] == ' ' || word[i] == '\t') {
            word[i] = '~';
        }
        i++;
    }
}

void display_text(char *text) {
    char *word = strtok(text, " ");
    while (word != NULL) {
        highlight_word(word);
        printf("%s ", word);
        word = strtok(NULL, " ");
    }
    printf("\n");
}

int main(void) {
    init_dict();
    char *text = "This is a sample text file.\nIt has many words and phrases.\n";
    display_text(text);
    return 0;
}