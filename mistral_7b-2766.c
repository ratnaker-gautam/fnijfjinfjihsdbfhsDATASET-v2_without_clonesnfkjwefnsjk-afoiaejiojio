//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    unsigned char data[8];
    int parity;
} BitPackedWord;

void encode(BitPackedWord* word) {
    int i, sum = 0;
    for (i = 0; i < 8; i++) {
        sum += word->data[i];
    }
    word->parity = sum % 2;
}

void decode(BitPackedWord* word) {
    int i, parity_check = 1;
    for (i = 0; i < 8; i++) {
        parity_check ^= word->data[i];
    }
    if (parity_check != word->parity) {
        fprintf(stderr, "Error detected during decoding.\n");
        exit(1);
    }
}

void print_bit_packed_word(BitPackedWord word) {
    int i;
    for (i = 0; i < 8; i++) {
        printf("%d", word.data[i]);
    }
    printf("%d", word.parity);
}

int main() {
    BitPackedWord message = {
        .data = {1, 0, 1, 1, 1, 0, 1, 1}
    };

    encode(&message);
    print_bit_packed_word(message);

    printf("\n");

    BitPackedWord received = {
        .data = {1, 0, 1, 1, 1, 0, 1, 1, 1} // with an error
    };

    decode(&received);
    print_bit_packed_word(received);

    return 0;
}