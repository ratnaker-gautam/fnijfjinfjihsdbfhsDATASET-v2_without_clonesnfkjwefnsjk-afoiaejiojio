//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: secure
#define _CRT_SECURE_NO_WARNINGS
#define MAX_BUFFER 1024
#define CWORD "CWORD"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

void read_file(FILE *fp, char *buffer, size_t size) {
    size_t bytes_read = 0;
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    while ((bytes_read = fread(buffer, sizeof(char), size - 1, fp)) > 0) {
        buffer[bytes_read] = '\0';
        process_line(buffer);
    }
    if (ferror(fp)) {
        perror("Error reading file");
        exit(EXIT_FAILURE);
    }
    fclose(fp);
}

void process_line(char *line) {
    char *token = strtok(line, " ");
    size_t counter = 0;
    while (token != NULL) {
        if (strcmp(token, CWORD) == 0) {
            counter++;
        }
        token = strtok(NULL, " ");
    }
    printf("%s: %ld\n", CWORD, counter);
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char buffer[MAX_BUFFER] = {0};
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    read_file(fp, buffer, MAX_BUFFER);
    return EXIT_SUCCESS;
}