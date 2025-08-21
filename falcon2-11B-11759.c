//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_CHAR 256

typedef struct {
    int code;
    int count;
} code_table;

void create_code_table() {
    code_table table[MAX_CHAR];
    int i;
    for (i = 0; i < MAX_CHAR; i++) {
        table[i].code = i;
        table[i].count = 0;
    }
    return;
}

void dump_code_table(code_table *table) {
    int i;
    for (i = 0; i < MAX_CHAR; i++) {
        printf("%c: %d %d\n", i, table[i].code, table[i].count);
    }
    return;
}

int find_code(char c, code_table *table) {
    int i;
    for (i = 0; i < MAX_CHAR; i++) {
        if (c == table[i].code) {
            return i;
        }
    }
    return -1;
}

void add_code(char c, code_table *table) {
    int i;
    for (i = 0; i < MAX_CHAR; i++) {
        if (c == table[i].code) {
            table[i].count++;
            return;
        }
    }
    table[c].code = (c < MAX_CHAR)? c : -1;
    table[c].count = 1;
    return;
}

int compress(const char *input, int len, char *output) {
    code_table table[MAX_CHAR];
    create_code_table();
    int i, j, k, n, c;
    int output_len = 0;
    for (i = 0; i < len; i++) {
        c = input[i];
        if (c == '\n' || c == '\r' || c == '\t') {
            add_code(c, &table);
        } else {
            n = find_code(c, &table);
            if (n == -1) {
                add_code(c, &table);
            } else {
                output[output_len] = n;
                output_len++;
            }
        }
    }
    output[output_len] = '\0';
    return output_len;
}

int decompress(const char *input, int len, char *output) {
    code_table table[MAX_CHAR];
    create_code_table();
    int i, j, k, n, c;
    int output_len = 0;
    for (i = 0; i < len; i++) {
        n = input[i] - 1;
        c = table[n].code;
        if (c == '\n' || c == '\r' || c == '\t') {
            output[output_len] = c;
            output_len++;
        } else {
            output[output_len] = input[i + 1];
            output[output_len + 1] = input[i + 2];
            output[output_len + 2] = input[i + 3];
            output_len += 3;
        }
    }
    output[output_len] = '\0';
    return output_len;
}

int main() {
    char input[] = "hello world";
    char output[100];
    int len = strlen(input);
    int output_len;

    output_len = compress(input, len, output);
    printf("Input: %s\n", input);
    printf("Compressed: %s\n", output);
    printf("Output length: %d\n", output_len);

    output_len = decompress(output, output_len, input);
    printf("Decompressed: %s\n", input);
    return 0;
}