//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LEN 16
#define MAX_DICT_SIZE 4096

typedef struct {
    unsigned char code;
    char *string;
} DictEntry;

DictEntry dict[MAX_DICT_SIZE];
int dict_size = 0;

void add_to_dict(char *string) {
    if (dict_size >= MAX_DICT_SIZE) {
        return;
    }

    dict[dict_size].code = dict_size;
    dict[dict_size].string = malloc(strlen(string) + 1);
    strcpy(dict[dict_size].string, string);
    dict_size++;
}

unsigned char *compress(char *input) {
    int input_len = strlen(input);
    unsigned char *output = malloc(input_len);
    int output_len = 0;

    int i = 0;
    int j = 0;
    while (i < input_len) {
        j = i + 1;
        while (j < input_len && input[j] == input[i]) {
            j++;
        }

        int code = -1;
        for (int k = 0; k < dict_size; k++) {
            if (strcmp(dict[k].string, input + i) == 0) {
                code = dict[k].code;
                break;
            }
        }

        if (code == -1) {
            add_to_dict(input + i);
            code = dict[dict_size - 1].code;
        }

        output[output_len++] = code;
        output[output_len++] = j - i;

        i = j;
    }

    return output;
}

char *decompress(unsigned char *input, int input_len) {
    char *output = malloc(input_len);
    int output_len = 0;

    int i = 0;
    while (i < input_len) {
        unsigned char code = input[i++];
        int repeat_count = input[i++];

        for (int j = 0; j < repeat_count; j++) {
            output[output_len++] = dict[code].string[j];
        }
    }

    return output;
}

int main() {
    char *input = "AAAAAAAAAABBBBBBBBBBBBBBBBBBBBBBBB";

    unsigned char *compressed = compress(input);
    int compressed_len = strlen((char *)compressed);

    printf("Original string: %s\n", input);
    printf("Compressed string: ");
    for (int i = 0; i < compressed_len; i++) {
        printf("%02X ", compressed[i]);
    }
    printf("\n");

    char *decompressed = decompress(compressed, compressed_len);
    printf("Decompressed string: %s\n", decompressed);

    return 0;
}