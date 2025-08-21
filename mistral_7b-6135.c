//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define BUFFER_SIZE 8192
#define MIN_RUN_LENGTH 4
#define MAX_ERRORS 10

typedef struct {
    char data[BUFFER_SIZE];
    size_t read;
    size_t write;
} circular_buffer;

bool is_valid_character(char c) {
    return isalnum(c) || isspace(c) || c == '_' || c == '.' || c == '-';
}

void knuth_morris_pratt(const char *pattern, circular_buffer *buffer) {
    size_t M = strlen(pattern), m = buffer->write - M, i, j, k;
    if (m < 0) m += BUFFER_SIZE;

    int next[256] = {-1};
    for (i = 0; i < M; i++) next[pattern[i]] = i;

    for (i = 0, j = m; j < buffer->write; i = j) {
        while (next[buffer->data[j]] != -1 && j + next[buffer->data[j]] < buffer->write) j++;
        if (i == next[buffer->data[j]]) {
            size_t offset = j - i;
            if (offset + M <= buffer->write) {
                for (k = 0; k < M; k++)
                    if (buffer->data[k + i] != pattern[k]) break;
                if (k == M) printf("Match found at byte %lu.\n", i);
            }
            i = j;
        } else j++;
    }
}

void process_line(const char *line, circular_buffer *buffer) {
    size_t line_length = strlen(line), i;

    for (i = 0; i < line_length; i++) {
        if (!is_valid_character(line[i])) continue;

        buffer->data[buffer->write++] = line[i];
        if (buffer->write >= BUFFER_SIZE) {
            knuth_morris_pratt(".data", buffer);
            buffer->read += buffer->write - BUFFER_SIZE;
            buffer->write -= (buffer->write - BUFFER_SIZE);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <corrupted_file>\n", argv[0]);
        return 1;
    }

    FILE *input = fopen(argv[1], "rb");
    if (input == NULL) {
        perror("Error opening file");
        return 1;
    }

    circular_buffer buffer = {0};

    char line[MAX_LINE_LENGTH];
    size_t line_length;

    while ((line_length = fgets(line, MAX_LINE_LENGTH, input)) != EOF) {
        process_line(line, &buffer);
    }

    knuth_morris_pratt(".data", &buffer);

    fclose(input);

    return 0;
}