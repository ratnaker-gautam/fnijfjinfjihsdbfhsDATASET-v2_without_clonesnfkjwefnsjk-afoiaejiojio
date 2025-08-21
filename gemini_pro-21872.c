//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR_COUNT 256

typedef struct {
    unsigned char character;
    unsigned int frequency;
} CharFreq;

typedef struct {
    unsigned int* frequency;
    char** code;
} HuffmanTree;

CharFreq char_freqs[MAX_CHAR_COUNT];

void count_characters(const char* str) {
    memset(char_freqs, 0, sizeof(char_freqs));

    size_t len = strlen(str);
    for (size_t i = 0; i < len; i++) {
        char_freqs[str[i]].character = str[i];
        char_freqs[str[i]].frequency++;
    }
}

int compare_char_freqs(const void* a, const void* b) {
    const CharFreq* cf1 = (const CharFreq*)a;
    const CharFreq* cf2 = (const CharFreq*)b;

    return cf1->frequency - cf2->frequency;
}

HuffmanTree create_huffman_tree(const char* str) {
    count_characters(str);

    size_t num_chars = 0;
    for (size_t i = 0; i < MAX_CHAR_COUNT; i++) {
        if (char_freqs[i].frequency > 0) {
            num_chars++;
        }
    }

    HuffmanTree tree;
    tree.frequency = malloc(num_chars * sizeof(unsigned int));
    tree.code = malloc(num_chars * sizeof(char*));

    size_t index = 0;
    for (size_t i = 0; i < MAX_CHAR_COUNT; i++) {
        if (char_freqs[i].frequency > 0) {
            tree.frequency[index] = char_freqs[i].frequency;
            tree.code[index] = malloc(256);
            index++;
        }
    }

    qsort(tree.frequency, num_chars, sizeof(unsigned int), compare_char_freqs);

    while (num_chars > 1) {
        size_t min1_index = 0;
        size_t min2_index = 1;

        unsigned int min1 = tree.frequency[min1_index];
        unsigned int min2 = tree.frequency[min2_index];

        while (min1 == 0) {
            min1_index++;
            min1 = tree.frequency[min1_index];
        }

        while (min2 == 0) {
            min2_index++;
            min2 = tree.frequency[min2_index];
        }

        for (size_t i = min2_index + 1; i < num_chars; i++) {
            if (tree.frequency[i] < min2) {
                min2 = tree.frequency[i];
                min2_index = i;
            }
        }

        unsigned int new_freq = min1 + min2;

        strcpy(tree.code[num_chars - 1], "0");
        strcat(tree.code[num_chars - 1], tree.code[min1_index]);

        strcpy(tree.code[num_chars - 2], "1");
        strcat(tree.code[num_chars - 2], tree.code[min2_index]);

        tree.frequency[min1_index] = new_freq;
        tree.frequency[min2_index] = 0;

        qsort(tree.frequency, num_chars, sizeof(unsigned int), compare_char_freqs);

        num_chars--;
    }

    return tree;
}

void print_huffman_code(HuffmanTree tree) {
    for (size_t i = 0; i < MAX_CHAR_COUNT; i++) {
        if (char_freqs[i].frequency > 0) {
            printf("%c: %s\n", char_freqs[i].character, tree.code[i]);
        }
    }
}

void encode_string(const char* str, HuffmanTree tree) {
    size_t len = strlen(str);
    char* encoded_str = malloc(len * 8 + 1);
    encoded_str[0] = '\0';

    for (size_t i = 0; i < len; i++) {
        strcat(encoded_str, tree.code[str[i] - ' ']);
    }

    printf("Encoded string: %s\n", encoded_str);
}

void decode_string(const char* encoded_str, HuffmanTree tree) {
    size_t len = strlen(encoded_str);
    char* decoded_str = malloc(len + 1);
    decoded_str[0] = '\0';

    size_t index = 0;
    size_t code_index = 0;
    while (index < len) {
        size_t i = 0;
        while (tree.code[i] != NULL) {
            if (strcmp(tree.code[i], encoded_str + index) == 0) {
                decoded_str[code_index] = char_freqs[i].character;
                code_index++;
                index += strlen(tree.code[i]);
                break;
            }
            i++;
        }
    }

    printf("Decoded string: %s\n", decoded_str);
}

int main() {
    const char* str = "Hello world";

    HuffmanTree tree = create_huffman_tree(str);
    print_huffman_code(tree);
    encode_string(str, tree);
    decode_string("00011010001111100000001100001011", tree);

    return 0;
}