//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char keyword[MAX_WORD_LENGTH];
    int frequency;
} Keyword;

void initialize_keyword(Keyword *keyword) {
    strcpy(keyword->keyword, "");
    keyword->frequency = 0;
}

void add_keyword(Keyword *keyword, const char *word) {
    strcat(keyword->keyword, word);
    keyword->keyword[strlen(keyword->keyword) - 1] = '\0';
    keyword->frequency++;
}

void print_keyword(const Keyword *keyword) {
    printf("%s: %d\n", keyword->keyword, keyword->frequency);
}

int main(int argc, char **argv) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Keyword keywords[10];

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    for (int i = 0; i < 10; i++) {
        initialize_keyword(&keywords[i]);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            for (int i = 0; i < 10; i++) {
                if (strcmp(keywords[i].keyword, word) == 0) {
                    add_keyword(&keywords[i], word);
                    break;
                }
            }
            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    for (int i = 0; i < 10; i++) {
        print_keyword(&keywords[i]);
    }

    return 0;
}