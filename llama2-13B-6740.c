//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: curious
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 1024
#define REP_FACTOR 2

void compression_algorithm(char *input_str, char *output_str) {
    int i, j, k, rep_len = 0;
    char curr_char, prev_char, next_char;

    // Step 1: Sliding Window of Size REP_FACTOR
    for (i = 0; i < strlen(input_str); i++) {
        curr_char = input_str[i];
        if (rep_len == 0) {
            rep_len = 1;
            continue;
        }

        // Check for Repetition
        if (curr_char == prev_char) {
            rep_len++;
            if (rep_len == REP_FACTOR) {
                // Repetition Found!
                for (j = 0; j < REP_FACTOR - 1; j++) {
                    output_str[i + j] = curr_char;
                }
                i += REP_FACTOR - 1;
                rep_len = 0;
            }
        } else {
            // End of Repetition
            rep_len = 0;
        }

        // Update Previous and Next Characters
        prev_char = curr_char;
        next_char = input_str[i + 1];
    }

    // Step 2: Huffman Coding
    for (i = 0; i < strlen(input_str); i++) {
        if (rep_len > 0) {
            // Huffman Code for Repetition
            for (j = 0; j < rep_len; j++) {
                output_str[i + j] = '0' + (j % 2);
            }
            i += rep_len;
            rep_len = 0;
        }

        // Huffman Code for Individual Characters
        curr_char = input_str[i];
        if (curr_char >= 'a' && curr_char <= 'z') {
            output_str[i] = '0' + (curr_char - 'a');
        } else if (curr_char >= 'A' && curr_char <= 'Z') {
            output_str[i] = '0' + (curr_char - 'A');
        } else {
            output_str[i] = curr_char + 32;
        }
    }
}

int main() {
    char input_str[] = "The quick brown fox jumps over the lazy dog";
    char output_str[strlen(input_str)];

    compression_algorithm(input_str, output_str);

    printf("Compressed Strings: %s\n", output_str);

    return 0;
}