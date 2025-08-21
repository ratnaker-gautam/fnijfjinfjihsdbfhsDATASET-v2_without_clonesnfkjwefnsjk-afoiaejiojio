//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 5000
#define MAX_TOKEN_SIZE 256

struct token {
    char *value;
    int count;
};

struct line {
    char *data;
    int length;
};

struct log_file {
    int num_lines;
    struct line *lines;
    struct token *tokens;
};

void init_tokens(struct token *tokens) {
    memset(tokens, 0, sizeof(struct token) * MAX_TOKEN_SIZE);
}

void add_token(struct token *tokens, char *value) {
    int i;
    for (i = 0; i < MAX_TOKEN_SIZE; i++) {
        if (tokens[i].value == NULL) {
            tokens[i].value = strdup(value);
            tokens[i].count = 1;
            return;
        } else if (strcmp(tokens[i].value, value) == 0) {
            tokens[i].count++;
            return;
        }
    }
}

void print_tokens(struct token *tokens) {
    int i;
    for (i = 0; i < MAX_TOKEN_SIZE; i++) {
        if (tokens[i].value!= NULL) {
            printf("%s: %d\n", tokens[i].value, tokens[i].count);
        }
    }
}

void init_line(struct line *line) {
    line->data = NULL;
    line->length = 0;
}

void add_line(struct log_file *log, char *data) {
    struct line *line = &log->lines[log->num_lines];
    init_line(line);
    line->data = strdup(data);
    line->length = strlen(data);
    log->num_lines++;
}

void print_lines(struct log_file *log) {
    int i;
    for (i = 0; i < log->num_lines; i++) {
        printf("%s\n", log->lines[i].data);
    }
}

void init_log_file(struct log_file *log) {
    memset(log, 0, sizeof(struct log_file));
    log->num_lines = 0;
}

int main(int argc, char **argv) {
    FILE *fp;
    char buffer[1024];
    struct log_file log;

    init_log_file(&log);
    init_tokens(log.tokens);

    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), fp)!= NULL) {
        add_line(&log, buffer);
    }

    fclose(fp);

    print_tokens(log.tokens);
    print_lines(&log);

    return 0;
}