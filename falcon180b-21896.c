//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 30

int word_count = 0;
char words[MAX_WORDS][MAX_WORD_LEN];

int is_word_char(char c) {
    return isalpha(c) || isdigit(c);
}

void add_word(char* word) {
    if (word_count >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        return;
    }

    int len = strlen(word);
    if (len >= MAX_WORD_LEN) {
        printf("Error: Word too long.\n");
        return;
    }

    strcpy(words[word_count], word);
    word_count++;
}

void print_words() {
    if (word_count == 0) {
        printf("No words found.\n");
        return;
    }

    printf("Words:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s\n", words[i]);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <text_file>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char* word = strtok(line, " ");
        while (word!= NULL) {
            add_word(word);
            word = strtok(NULL, " ");
        }
    }

    fclose(file);
    print_words();

    return 0;
}