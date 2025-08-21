//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define BUF_SIZE 4096
#define MAX_CODE 256

typedef struct {
    int next, output;
} entry_t;

entry_t dict[MAX_CODE];
int next_code, input;
unsigned char input_buf[BUF_SIZE], output_buf[BUF_SIZE];
int buf_pos = 0;

void add_code(unsigned char c) {
    entry_t *new_entry;
    int pos;

    for (pos = next_code; pos > 0 && dict[pos - 1].output != c; pos--);

    if (pos > 0) next_code = dict[pos].next;
    else {
        if (next_code == MAX_CODE) {
            printf("Error: dictionary is full\n");
            exit(EXIT_FAILURE);
        }

        new_entry = &dict[next_code++];
        new_entry->next = (pos > 0) ? dict[pos].next : 0;
        new_entry->output = c;
    }
}

int compress(FILE *input_file, FILE *output_file) {
    unsigned char c;
    int flush = 0;

    next_code = 0;
    input = getc(input_file);

    while (input != EOF) {
        add_code(input);
        output_buf[buf_pos++] = next_code - 1;

        if (buf_pos >= BUF_SIZE) {
            fwrite(output_buf, sizeof(unsigned char), buf_pos, output_file);
            buf_pos = 0;
            flush = 1;
        }

        input = getc(input_file);
    }

    if (flush) {
        fwrite(output_buf, sizeof(unsigned char), buf_pos, output_file);
    }

    return 0;
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    FILE *output_file = fopen(argv[2], "wb");
    if (output_file == NULL) {
        perror("Error opening output file");
        fclose(input_file);
        exit(EXIT_FAILURE);
    }

    compress(input_file, output_file);

    fclose(input_file);
    fclose(output_file);

    return 0;
}