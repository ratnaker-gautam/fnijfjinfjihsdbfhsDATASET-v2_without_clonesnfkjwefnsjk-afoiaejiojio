//Falcon2-11B DATASET v1.0 Category: Data mining ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_info;

word_info words[MAX_WORDS];
int num_words = 0;

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }
    
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file '%s'\n", argv[1]);
        exit(1);
    }
    
    char line[MAX_WORD_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        char* word = strtok(line, " \t\n");
        while (word!= NULL) {
            for (int i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            word = strtok(NULL, " \t\n");
            num_words++;
        }
    }
    
    fclose(file);
    
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
    
    return 0;
}