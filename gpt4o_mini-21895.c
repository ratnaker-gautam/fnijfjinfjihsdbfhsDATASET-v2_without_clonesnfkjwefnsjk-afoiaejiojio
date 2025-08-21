//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024

typedef struct {
    char character;
    int frequency;
} CharFreq;

void calculate_frequency(const char *input, CharFreq *freq_array, int *unique_count) {
    int i, j;
    int found;

    *unique_count = 0;
    for (i = 0; input[i]; i++) {
        found = 0;
        for (j = 0; j < *unique_count; j++) {
            if (freq_array[j].character == input[i]) {
                freq_array[j].frequency++;
                found = 1;
                break;
            }
        }
        if (!found) {
            freq_array[*unique_count].character = input[i];
            freq_array[*unique_count].frequency = 1;
            (*unique_count)++;
        }
    }
}

void sort_frequency(CharFreq *freq_array, int unique_count) {
    CharFreq temp;
    for (int i = 0; i < unique_count - 1; i++) {
        for (int j = i + 1; j < unique_count; j++) {
            if (freq_array[i].frequency < freq_array[j].frequency) {
                temp = freq_array[i];
                freq_array[i] = freq_array[j];
                freq_array[j] = temp;
            }
        }
    }
}

void generate_code(CharFreq *freq_array, int unique_count, char codes[][MAX_LEN]) {
    for (int i = 0; i < unique_count; i++) {
        for (int j = 0; j < i; j++) {
            strncat(codes[i], "0", 1);
        }
        strcat(codes[i], "1");
    }
}

void compress(const char *input, const CharFreq *freq_array, int unique_count, const char codes[][MAX_LEN], char *output) {
    output[0] = '\0'; // Initialize output buffer

    for (int i = 0; input[i]; i++) {
        for (int j = 0; j < unique_count; j++) {
            if (input[i] == freq_array[j].character) {
                strcat(output, codes[j]);
                break;
            }
        }
    }
}

void print_frequency(const CharFreq *freq_array, int unique_count) {
    printf("Character Frequencies:\n");
    for (int i = 0; i < unique_count; i++) {
        printf("%c: %d\n", freq_array[i].character, freq_array[i].frequency);
    }
}

int main() {
    char input[MAX_LEN];
    CharFreq freq_array[MAX_LEN];
    char codes[MAX_LEN][MAX_LEN];
    int unique_count;
    char compressed_output[MAX_LEN * 8]; // Enough space for the compressed output

    printf("Enter the text to compress: ");
    fgets(input, MAX_LEN, stdin);
    input[strcspn(input, "\n")] = 0; // Remove the newline character

    calculate_frequency(input, freq_array, &unique_count);
    sort_frequency(freq_array, unique_count);

    for (int i = 0; i < unique_count; i++) {
        codes[i][0] = '\0'; // Initialize code buffer
    }

    generate_code(freq_array, unique_count, codes);

    compress(input, freq_array, unique_count, codes, compressed_output);

    print_frequency(freq_array, unique_count);
    printf("Compressed Output: %s\n", compressed_output);

    return 0;
}