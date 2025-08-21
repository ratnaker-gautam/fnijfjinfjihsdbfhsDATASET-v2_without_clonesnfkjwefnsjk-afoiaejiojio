//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100

int is_word(char *word) {
    while (*word) {
        if (!isalnum(*word) && *word != '\'' && *word != '-') {
            return 0;
        }
        word++;
    }
    return 1;
}

void count_words(FILE *file) {
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    
    while (fgets(line, sizeof(line), file)) {
        char *line_ptr = line;
        while (*line_ptr) {
            // Skip spaces and punctuation
            while (isspace(*line_ptr)) line_ptr++;
            
            char *word_start = line_ptr;
            while (isalnum(*line_ptr) || *line_ptr == '\'' || *line_ptr == '-') {
                line_ptr++;
            }
            
            if (line_ptr > word_start) {
                strncpy(word, word_start, line_ptr - word_start);
                word[line_ptr - word_start] = '\0';
                
                if (is_word(word)) {
                    word_count++;
                }
            }
        }
    }
    
    printf("In the realm of letters and space, %d wondrous words found their place!\n", word_count);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Alas! No scroll provided!\n");
        printf("Invoke it like 'word_count_tool <filename.txt>' to unveil the mystery of word count!\n");
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Ah, the scroll of text is missing! Could not open the file");
        return EXIT_FAILURE;
    }

    printf("The enchanted scroll '%s' is being read...\n", argv[1]);
    count_words(file);

    fclose(file);
    printf("Thus the tale of words has been told. May your journeys continue with stories untold!\n");
    return EXIT_SUCCESS;
}