//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    int line_count;
    int word_count;
    int char_count;
} Metadata;

void initialize_metadata(Metadata *meta) {
    meta->line_count = 0;
    meta->word_count = 0;
    meta->char_count = 0;
}

int is_space(char c) {
    return isspace((unsigned char)c);
}

void extract_metadata(FILE *file, Metadata *meta) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) != NULL) {
        meta->line_count++;

        meta->char_count += strlen(line);
        
        int in_word = 0;
        for (int i = 0; line[i] != '\0'; i++) {
            if (is_space(line[i])) {
                if (in_word) {
                    meta->word_count++;
                    in_word = 0;
                }
            } else {
                in_word = 1;
            }
        }
        if (in_word) {
            meta->word_count++;
        }
    }
}

void print_metadata(const Metadata *meta) {
    printf("Metadata:\n");
    printf("Lines: %d\n", meta->line_count);
    printf("Words: %d\n", meta->word_count);
    printf("Characters: %d\n", meta->char_count);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    Metadata metadata;
    initialize_metadata(&metadata);
    
    extract_metadata(file, &metadata);
    fclose(file);
    
    print_metadata(&metadata);
    
    return EXIT_SUCCESS;
}