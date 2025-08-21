//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024
#define DICTIONARY_SIZE 256

typedef struct {
    unsigned char data[MAX_SIZE];
    int length;
} Input;

typedef struct {
    int offset;
    int length;
    unsigned char next_char;
} Token;

typedef struct {
    Token tokens[MAX_SIZE];
    int count;
} Output;

void initializeInput(Input *input, const char *str) {
    input->length = strlen(str);
    for (int i = 0; i < input->length; i++) {
        input->data[i] = str[i];
    }
}

void initializeOutput(Output *output) {
    output->count = 0;
}

int findLongestMatch(Input *input, int pos, int *offset, int *length) {
    *offset = *length = 0;

    for (int i = 0; i < pos; i++) {
        int current_length = 0;
        while (pos + current_length < input->length &&
               input->data[i + current_length] == input->data[pos + current_length]) {
            current_length++;
        }

        if (current_length > *length) {
            *length = current_length;
            *offset = pos - i;
        }
    }

    return *length > 0;
}

void compress(Input *input, Output *output) {
    int i = 0;
    while (i < input->length) {
        int offset, length;

        if (findLongestMatch(input, i, &offset, &length)) {
            Token token;
            token.offset = offset;
            token.length = length;

            token.next_char = (i + length < input->length) ? input->data[i + length] : 0;

            output->tokens[output->count++] = token;
            i += length + 1;
        } else {
            Token token = {0, 0, input->data[i]};
            output->tokens[output->count++] = token;
            i++;
        }
    }
}

void printToken(const Token *token) {
    if (token->length > 0) {
        printf("Offset: %d, Length: %d, Next Char: %c\n", token->offset, token->length, token->next_char);
    } else {
        printf("Literal: %c\n", token->next_char);
    }
}

void printOutput(Output *output) {
    for (int i = 0; i < output->count; i++) {
        printToken(&output->tokens[i]);
    }
}

void decompress(const Output *output, Input *decompressed) {
    int pos = 0;

    for (int i = 0; i < output->count; i++) {
        Token token = output->tokens[i];

        if (token.length > 0) {
            int start = pos - token.offset;
            for (int j = 0; j < token.length; j++) {
                decompressed->data[pos++] = decompressed->data[start + j];
            }
            if (token.next_char) {
                decompressed->data[pos++] = token.next_char;
            }
        } else {
            decompressed->data[pos++] = token.next_char;
        }
    }
    decompressed->length = pos;
}

void printDecompressed(const Input *decompressed) {
    for (int i = 0; i < decompressed->length; i++) {
        putchar(decompressed->data[i]);
    }
    putchar('\n');
}

int main() {
    Input input;
    Output output;
    Input decompressed;

    const char *data = "ABABABABAABA";
    
    initializeInput(&input, data);
    initializeOutput(&output);

    printf("Original Input: %s\n", data);
    compress(&input, &output);
    
    printf("Compressed Output:\n");
    printOutput(&output);

    initializeInput(&decompressed, "\0");
    decompress(&output, &decompressed);
    
    printf("Decompressed Output: ");
    printDecompressed(&decompressed);

    return 0;
}