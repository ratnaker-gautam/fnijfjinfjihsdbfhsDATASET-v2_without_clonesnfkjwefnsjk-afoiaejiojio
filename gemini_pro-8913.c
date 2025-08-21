//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: irregular
// A sprightly C compression algorithm that dances through your data like a nimble elf, leaving behind a trail of delightful bytes.

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int count;
    char symbol;
} Pair;

int compare(const void *a, const void *b) {
    Pair *x = (Pair *)a;
    Pair *y = (Pair *)b;
    return x->count - y->count;
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: %s <input-file> <output-file>\n", argv[0]);
        return 1;
    }

    FILE *in = fopen(argv[1], "rb");
    if (in == NULL) {
        perror("Error opening input file");
        return 1;
    }

    FILE *out = fopen(argv[2], "wb");
    if (out == NULL) {
        perror("Error opening output file");
        return 1;
    }

    // Count the frequency of each byte in the input file.
    int counts[256] = {0};
    int total_count = 0;
    int i;
    while ((i = fgetc(in)) != EOF) {
        counts[i]++;
        total_count++;
    }
    fclose(in);

    // Sort the bytes by frequency.
    Pair pairs[256];
    for (i = 0; i < 256; i++) {
        pairs[i].count = counts[i];
        pairs[i].symbol = (char)i;
    }
    qsort(pairs, 256, sizeof(Pair), compare);

    // Build a Huffman tree.
    while (total_count > 1) {
        int min1 = 0;
        int min2 = 1;
        while (pairs[min1].count == 0) min1++;
        while (pairs[min2].count == 0) min2++;
        Pair new_pair;
        new_pair.count = pairs[min1].count + pairs[min2].count;
        new_pair.symbol = '\0';
        pairs[min1] = new_pair;
        pairs[min2] = pairs[total_count - 1];
        total_count--;
        qsort(pairs, total_count, sizeof(Pair), compare);
    }

    // Get the Huffman code for each byte.
    char codes[256][128];
    for (i = 0; i < 256; i++) {
        codes[i][0] = '\0';
    }
    getCode(pairs, 0, codes);

    // Write the compressed data to the output file.
    in = fopen(argv[1], "rb");
    while ((i = fgetc(in)) != EOF) {
        fprintf(out, "%s", codes[i]);
    }
    fclose(in);
    fclose(out);

    printf("Compressed %s to %s successfully.\n", argv[1], argv[2]);
    return 0;
}

// Get the Huffman code for a given byte.
void getCode(Pair *pairs, int index, char codes[][128]) {
    if (pairs[index].symbol != '\0') {
        codes[pairs[index].symbol][0] = '1';
        codes[pairs[index].symbol][1] = '\0';
        return;
    }

    getCode(pairs, 2 * index + 1, codes);
    int len = strlen(codes[pairs[2 * index + 1].symbol]);
    codes[pairs[index].symbol][len] = '0';
    codes[pairs[index].symbol][len + 1] = '\0';
    strcat(codes[pairs[index].symbol], codes[pairs[2 * index + 1].symbol]);

    getCode(pairs, 2 * index + 2, codes);
    len = strlen(codes[pairs[2 * index + 2].symbol]);
    codes[pairs[index].symbol][len] = '1';
    codes[pairs[index].symbol][len + 1] = '\0';
    strcat(codes[pairs[index].symbol], codes[pairs[2 * index + 2].symbol]);
}