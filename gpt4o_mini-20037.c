//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 32
#define MAX_WORDS_PER_LINE 50

typedef struct {
    char *words[MAX_WORDS_PER_LINE];
    int count;
} WordList;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void free_wordlist(WordList *wl) {
    for (int i = 0; i < wl->count; i++) {
        free(wl->words[i]);
    }
}

void process_line(const char *line, WordList *wl) {
    char temp[MAX_LINE_LENGTH];
    strncpy(temp, line, MAX_LINE_LENGTH);
    
    char *token = strtok(temp, " \t\n");
    while (token != NULL && wl->count < MAX_WORDS_PER_LINE) {
        wl->words[wl->count] = malloc((strlen(token) + 1) * sizeof(char));
        if (!wl->words[wl->count]) {
            fprintf(stderr, "Memory allocation error!\n");
            exit(EXIT_FAILURE);
        }
        
        strcpy(wl->words[wl->count], token);
        to_lowercase(wl->words[wl->count]);
        wl->count++;
        
        token = strtok(NULL, " \t\n");
    }
}

void print_wordlist(const WordList *wl) {
    printf("Words:\n");
    for (int i = 0; i < wl->count; i++) {
        printf("%s\n", wl->words[i]);
    }
}

void sort_wordlist(WordList *wl) {
    for (int i = 0; i < wl->count - 1; i++) {
        for (int j = i + 1; j < wl->count; j++) {
            if (strcmp(wl->words[i], wl->words[j]) > 0) {
                char *temp = wl->words[i];
                wl->words[i] = wl->words[j];
                wl->words[j] = temp;
            }
        }
    }
}

void save_wordle(const WordList *wl, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Could not open file for writing: %s\n", filename);
        return;
    }
    
    for (int i = 0; i < wl->count; i++) {
        fprintf(file, "%s\n", wl->words[i]);
    }
    fclose(file);
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (!file) {
        fprintf(stderr, "Could not open input.txt\n");
        return EXIT_FAILURE;
    }
    
    WordList wl;
    wl.count = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        process_line(line, &wl);
    }

    fclose(file);
    
    sort_wordlist(&wl);
    print_wordlist(&wl);
    save_wordle(&wl, "output.txt");
    
    free_wordlist(&wl);
    
    printf("Processed and saved words to output.txt\n");
    
    return EXIT_SUCCESS;
}