//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_LENGTH 1024
#define MAX_CODES 64

typedef struct {
    int freq;
    char code;
} code_t;

static void build_huffman_tree(char *text, int len, code_t *codes);
static void encode(char *text, int len, code_t *codes);
static void decode(char *text, int len, code_t *codes);

int main() {
    char text[] = "Hello, world!";
    int len = strlen(text);
    code_t codes[MAX_CODES];

    build_huffman_tree(text, len, codes);
    encode(text, len, codes);
    printf("Encoded text: ");
    for (int i = 0; i < len; i++) {
        printf("%c", codes[i].code);
    }
    printf("\n");

    decode(text, len, codes);
    printf("Decoded text: ");
    for (int i = 0; i < len; i++) {
        printf("%c", text[i]);
    }
    printf("\n");

    return 0;
}

static void build_huffman_tree(char *text, int len, code_t *codes) {
    int i, j, min_code = 0, freq[256];
    for (i = 0; i < len; i++) {
        freq[text[i] - 'a']++;
    }

    for (i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            for (j = 0; j < MAX_CODES; j++) {
                if (codes[j].freq == 0) {
                    codes[j].freq = freq[i];
                    codes[j].code = i + 'a';
                    break;
                } else if (codes[j].freq > freq[i]) {
                    codes[j].freq = freq[i];
                    codes[j].code = i + 'a';
                }
            }
        }
    }
}

static void encode(char *text, int len, code_t *codes) {
    int i, j, curr_code = 0;
    for (i = 0; i < len; i++) {
        char c = text[i];
        if (c >= 'a' && c <= 'z') {
            curr_code = codes[c - 'a'].code;
        } else {
            curr_code = 'z' + (c - 'a');
        }
        text[i] = curr_code;
    }
}

static void decode(char *text, int len, code_t *codes) {
    int i, j;
    for (i = 0; i < len; i++) {
        char c = text[i];
        if (c >= 'a' && c <= 'z') {
            c = codes[c - 'a'].code - 'a';
        } else {
            c = (c - 'z') << 1;
        }
        text[i] = c;
    }
}