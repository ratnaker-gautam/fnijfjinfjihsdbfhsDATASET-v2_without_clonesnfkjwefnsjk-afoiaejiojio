//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SYMBOLS 256
#define MAX_CODE_LEN 12

typedef struct {
    int code;
    int len;
} Code;

typedef struct {
    char symbol;
    int freq;
    int code;
} Symbol;

void init_symbols(Symbol symbols[]) {
    int i;
    for (i = 0; i < MAX_SYMBOLS; i++) {
        symbols[i].symbol = (char)i;
        symbols[i].freq = 0;
        symbols[i].code = 0;
    }
}

void init_codes(Code codes[]) {
    int i;
    for (i = 0; i < MAX_SYMBOLS; i++) {
        codes[i].code = 0;
        codes[i].len = 0;
    }
}

void build_codes(char text[], int len, Symbol symbols[], Code codes[]) {
    int i, j, k, max_freq = 0;
    for (i = 0; i < MAX_SYMBOLS; i++) {
        symbols[i].freq = 0;
    }
    for (i = 0; i < len; i++) {
        symbols[text[i]].freq++;
    }
    for (i = 0; i < MAX_SYMBOLS; i++) {
        if (symbols[i].freq > max_freq) {
            max_freq = symbols[i].freq;
        }
    }
    for (i = 0; i < MAX_SYMBOLS; i++) {
        codes[i].code = (i << (MAX_CODE_LEN - 1)) | (max_freq - symbols[i].freq);
        codes[i].len = max_freq - symbols[i].freq;
    }
}

void encode(char text[], int len, Symbol symbols[], Code codes[]) {
    int i, j, k;
    for (i = 0; i < len; i++) {
        printf("%c", text[i]);
    }
    printf("\n");
}

void decode(Symbol symbols[], Code codes[], int code, FILE *fp) {
    int i, j, k;
    for (i = 0; i < MAX_SYMBOLS; i++) {
        if (codes[i].code == code) {
            fprintf(fp, "%c", symbols[i].symbol);
            return;
        }
    }
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog. ";
    int len = strlen(text);
    Symbol symbols[MAX_SYMBOLS];
    Code codes[MAX_SYMBOLS];
    init_symbols(symbols);
    init_codes(codes);
    build_codes(text, len, symbols, codes);
    encode(text, len, symbols, codes);
    FILE *fp = fopen("output.txt", "w");
    int code;
    while ((code = getc(stdin))!= EOF) {
        decode(symbols, codes, code, fp);
    }
    fclose(fp);
    return 0;
}