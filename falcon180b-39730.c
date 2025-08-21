//Falcon-180B DATASET v1.0 Category: Huffman Coding Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 256
#define MAX_CODES 4096

typedef struct {
    char ch;
    int freq;
    int code;
} node;

void generate_codes(node codes[], int n) {
    int code = 0, i = 0;
    codes[0].code = 0;
    for (i = 1; i < n; i++) {
        if (codes[i].freq > codes[i - 1].freq) {
            codes[i].code = code;
            code += 1;
        } else {
            codes[i].code = codes[i - 1].code;
        }
    }
}

void build_tree(node codes[], int n) {
    int i, j, k;
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (codes[i].freq < codes[j].freq) {
                node temp = codes[i];
                codes[i] = codes[j];
                codes[j] = temp;
            }
        }
    }
}

void encode_message(node codes[], char message[], int len) {
    int i = 0, j = 0;
    while (i < len) {
        if (message[i] == '\0') {
            break;
        }
        j = 0;
        while (codes[j].ch!= message[i]) {
            j++;
        }
        codes[j].freq++;
        i++;
    }
}

void decode_message(node codes[], int len) {
    int i = 0;
    while (i < len) {
        printf("%c", codes[i].ch);
        i++;
    }
}

int main() {
    char message[] = "Cyberpunk is the future of programming";
    int len = strlen(message);
    node codes[MAX_CHARS];
    int i = 0;
    for (i = 0; i < MAX_CHARS; i++) {
        codes[i].ch = i;
        codes[i].freq = 0;
    }
    encode_message(codes, message, len);
    generate_codes(codes, len);
    build_tree(codes, len);
    printf("Encoded message: ");
    for (i = 0; i < len; i++) {
        printf("%d ", codes[i].code);
    }
    printf("\n");
    printf("Decoded message: ");
    decode_message(codes, len);
    printf("\n");
    return 0;
}