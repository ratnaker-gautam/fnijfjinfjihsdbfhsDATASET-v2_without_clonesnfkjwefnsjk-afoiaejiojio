//Falcon-180B DATASET v1.0 Category: Huffman Coding Implementation ; Style: grateful
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_CHAR 256
#define MAX_CODE_LEN 10

typedef struct {
    char ch;
    int freq;
    char code[MAX_CODE_LEN];
} node;

void init_codes(node codes[], int n) {
    for(int i=0; i<n; i++) {
        codes[i].freq = 0;
        codes[i].code[0] = '\0';
    }
}

int get_code(node codes[], char ch) {
    for(int i=0; i<MAX_CHAR; i++) {
        if(codes[i].ch == ch) {
            return i;
        }
    }
    return -1;
}

void encode(node codes[], char text[], int n) {
    int i=0;
    while(text[i]!= '\0') {
        codes[get_code(codes, text[i])].freq++;
        i++;
    }
}

void build_tree(node codes[], int n) {
    int i, j;
    for(i=0; i<n; i++) {
        if(codes[i].freq > 0) {
            for(j=0; j<MAX_CHAR; j++) {
                if(codes[j].freq > 0) {
                    if(codes[i].freq < codes[j].freq) {
                        node temp = codes[i];
                        codes[i] = codes[j];
                        codes[j] = temp;
                    }
                }
            }
        }
    }
}

void generate_codes(node codes[], int n, char code[], int len) {
    if(n == 1) {
        strcpy(code, "");
        return;
    }
    int i = 0;
    while(codes[i].freq == 0) {
        i++;
    }
    generate_codes(codes, i, code, len-1);
    code[len-1] = '0';
    generate_codes(codes, n-i, code+len, len);
}

void huffman_encode(char text[], int n, char code[], int len) {
    node codes[MAX_CHAR];
    init_codes(codes, MAX_CHAR);
    encode(codes, text, n);
    build_tree(codes, MAX_CHAR);
    generate_codes(codes, MAX_CHAR, code, len);
}

void huffman_decode(char text[], char code[], int len) {
    node codes[MAX_CHAR];
    init_codes(codes, MAX_CHAR);
    int i=0;
    while(code[i]!= '\0') {
        codes[get_code(codes, code[i])].freq++;
        i++;
    }
    build_tree(codes, MAX_CHAR);
    int j=0;
    for(int k=0; k<len; k++) {
        while(codes[j].freq == 0) {
            j++;
        }
        printf("%c", codes[j].ch);
        codes[j].freq--;
        j++;
        if(j == MAX_CHAR) {
            j = 0;
        }
    }
}

int main() {
    char text[] = "This is a test for Huffman coding algorithm";
    int n = strlen(text);
    char code[MAX_CODE_LEN];
    huffman_encode(text, n, code, MAX_CODE_LEN);
    printf("Encoded Text: %s\n", code);
    char decoded_text[MAX_CHAR];
    huffman_decode(code, decoded_text, MAX_CHAR);
    printf("Decoded Text: %s\n", decoded_text);
    return 0;
}