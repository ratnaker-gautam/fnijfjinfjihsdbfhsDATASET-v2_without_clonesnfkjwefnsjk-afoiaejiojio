//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 256
#define MAX_CODE 4096

typedef struct {
    char ch;
    int freq;
    int code;
} freq_t;

freq_t freq[MAX_CHARS];
int code[MAX_CHARS];

void init_freq(void) {
    int i;
    for (i = 0; i < MAX_CHARS; i++) {
        freq[i].ch = i;
        freq[i].freq = 0;
        freq[i].code = 0;
    }
}

void calc_freq(char *text) {
    int i;
    for (i = 0; i < strlen(text); i++) {
        freq[text[i]].freq++;
    }
}

void build_tree(void) {
    int i, j;
    freq_t *node;

    for (i = 0; i < MAX_CHARS; i++) {
        if (freq[i].freq > 0) {
            node = &freq[i];
            for (j = 0; j < MAX_CHARS; j++) {
                if (freq[j].freq > 0 && freq[j].freq < node->freq) {
                    node = &freq[j];
                }
            }
            freq[i].code = freq[node->ch].code + 1;
            freq[node->ch].code = 0;
        }
    }
}

void encode_text(char *text) {
    int i;
    for (i = 0; i < strlen(text); i++) {
        printf("%c", code[text[i]]);
    }
}

int main() {
    char *text = "The quick brown fox jumps over the lazy dog. ";
    int text_len = strlen(text);

    init_freq();
    calc_freq(text);
    build_tree();

    printf("Compressed Text: ");
    encode_text(text);

    return 0;
}