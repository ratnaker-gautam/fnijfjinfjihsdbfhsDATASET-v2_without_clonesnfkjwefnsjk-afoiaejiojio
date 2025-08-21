//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000
#define MAX_INDEX_COUNT 10000

typedef struct word_index {
    char word[MAX_WORD_LENGTH];
    int index;
} word_index_t;

typedef struct index_header {
    int word_count;
    word_index_t word_indices[MAX_WORD_COUNT];
} index_header_t;

FILE *input_file;
char *input_filename;
char *output_filename;
int word_count;
char *word_buffer;
index_header_t index_header;

void read_input_file() {
    char c;
    int i = 0;
    while ((c = fgetc(input_file))!= EOF) {
        if (isalpha(c)) {
            if (i >= MAX_WORD_LENGTH) {
                fprintf(stderr, "Error: Word too long.\n");
                exit(1);
            }
            word_buffer[i] = tolower(c);
            i++;
        } else {
            if (i > 0) {
                word_buffer[i] = '\0';
                add_word_to_index(&index_header, word_buffer);
                i = 0;
            }
        }
    }
    if (i > 0) {
        word_buffer[i] = '\0';
        add_word_to_index(&index_header, word_buffer);
    }
}

void add_word_to_index(index_header_t *header, char *word) {
    int i;
    for (i = 0; i < header->word_count; i++) {
        if (strcmp(header->word_indices[i].word, word) == 0) {
            printf("Duplicate word: %s\n", word);
            return;
        }
    }
    if (header->word_count >= MAX_WORD_COUNT) {
        fprintf(stderr, "Error: Too many words.\n");
        exit(1);
    }
    strcpy(header->word_indices[header->word_count].word, word);
    header->word_indices[header->word_count].index = word_count;
    header->word_count++;
    word_count++;
}

void write_output_file() {
    FILE *output_file;
    output_file = fopen(output_filename, "w");
    if (output_file == NULL) {
        fprintf(stderr, "Error: Could not open output file.\n");
        exit(1);
    }
    fprintf(output_file, "Word\tIndex\n");
    for (int i = 0; i < index_header.word_count; i++) {
        fprintf(output_file, "%s\t%d\n", index_header.word_indices[i].word, index_header.word_indices[i].index);
    }
    fclose(output_file);
}

int main(int argc, char *argv[]) {
    if (argc!= 4) {
        fprintf(stderr, "Usage: %s input_file output_file\n", argv[0]);
        exit(1);
    }
    input_filename = argv[1];
    output_filename = argv[2];
    input_file = fopen(input_filename, "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error: Could not open input file.\n");
        exit(1);
    }
    read_input_file();
    write_output_file();
    return 0;
}