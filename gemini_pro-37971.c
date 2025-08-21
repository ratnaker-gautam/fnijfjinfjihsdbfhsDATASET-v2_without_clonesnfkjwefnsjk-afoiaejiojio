//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The maximum number of characters in a compressed string.
#define MAX_COMPRESSED_SIZE 1024

// The maximum number of characters in a decompressed string.
#define MAX_DECOMPRESSED_SIZE 4096

// Compresses the given string using the LZ77 algorithm.
char* compress(char* input) {
    // The compressed string.
    char* compressed = malloc(MAX_COMPRESSED_SIZE);

    // The current position in the compressed string.
    int compressed_pos = 0;

    // The current position in the input string.
    int input_pos = 0;

    // The current search buffer.
    char* search_buffer = malloc(MAX_DECOMPRESSED_SIZE);

    // The current search buffer size.
    int search_buffer_size = 0;

    // The current search buffer position.
    int search_buffer_pos = 0;

    // The current match length.
    int match_length = 0;

    // The current match offset.
    int match_offset = 0;

    // Iterate over the input string.
    while (input_pos < strlen(input)) {
        // Get the current character from the input string.
        char current_char = input[input_pos];

        // Check if the current character is already in the search buffer.
        int found = 0;
        for (int i = 0; i < search_buffer_size; i++) {
            if (search_buffer[i] == current_char) {
                found = 1;
                break;
            }
        }

        // If the current character is not in the search buffer, add it to the search buffer and continue to the next character.
        if (!found) {
            search_buffer[search_buffer_size] = current_char;
            search_buffer_size++;
            input_pos++;
            continue;
        }

        // If the current character is in the search buffer, find the longest matching substring.
        for (int i = search_buffer_size - 1; i >= 0; i--) {
            if (search_buffer[i] == current_char) {
                int j = i + 1;
                int k = input_pos;
                while (j < search_buffer_size && k < strlen(input) && search_buffer[j] == input[k]) {
                    j++;
                    k++;
                }
                if (j - i > match_length) {
                    match_length = j - i;
                    match_offset = i;
                }
            }
        }

        // If the longest matching substring is at least 3 characters long, write a back-reference to the compressed string.
        if (match_length >= 3) {
            compressed[compressed_pos++] = (char)match_length;
            compressed[compressed_pos++] = (char)match_offset;
            input_pos += match_length;
            match_length = 0;
            match_offset = 0;
        } else {
            // Otherwise, write the current character to the compressed string.
            compressed[compressed_pos++] = current_char;
            input_pos++;
        }

        // If the search buffer is full, slide it to the left.
        if (search_buffer_size == MAX_DECOMPRESSED_SIZE) {
            for (int i = 0; i < search_buffer_size - 1; i++) {
                search_buffer[i] = search_buffer[i + 1];
            }
            search_buffer_size--;
        }
    }

    // Free the search buffer.
    free(search_buffer);

    // Return the compressed string.
    return compressed;
}

// Decompresses the given string using the LZ77 algorithm.
char* decompress(char* compressed) {
    // The decompressed string.
    char* decompressed = malloc(MAX_DECOMPRESSED_SIZE);

    // The current position in the decompressed string.
    int decompressed_pos = 0;

    // The current position in the compressed string.
    int compressed_pos = 0;

    // The current search buffer.
    char* search_buffer = malloc(MAX_DECOMPRESSED_SIZE);

    // The current search buffer size.
    int search_buffer_size = 0;

    // The current search buffer position.
    int search_buffer_pos = 0;

    // Iterate over the compressed string.
    while (compressed_pos < strlen(compressed)) {
        // Get the current byte from the compressed string.
        char current_byte = compressed[compressed_pos];

        // If the current byte is a back-reference, expand it.
        if (current_byte >= 3) {
            int match_length = current_byte;
            int match_offset = compressed[compressed_pos + 1];
            compressed_pos += 2;
            for (int i = 0; i < match_length; i++) {
                decompressed[decompressed_pos++] = search_buffer[match_offset + i];
            }
        } else {
            // Otherwise, add the current byte to the search buffer and decompressed string.
            search_buffer[search_buffer_size++] = current_byte;
            decompressed[decompressed_pos++] = current_byte;
            compressed_pos++;
        }

        // If the search buffer is full, slide it to the left.
        if (search_buffer_size == MAX_DECOMPRESSED_SIZE) {
            for (int i = 0; i < search_buffer_size - 1; i++) {
                search_buffer[i] = search_buffer[i + 1];
            }
            search_buffer_size--;
        }
    }

    // Free the search buffer.
    free(search_buffer);

    // Return the decompressed string.
    return decompressed;
}

int main() {
    // The input string.
    char* input = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Nullam rutrum nunc eget sapien bibendum, sit amet lobortis tellus pretium. Mauris varius ipsum velit, at lacinia tellus commodo a. Suspendisse potenti. Vestibulum accumsan, turpis ac hendrerit dignissim, eros magna mattis purus, id volutpat est risus quis leo.";

    // Compress the input string.
    char* compressed = compress(input);

    // Decompress the compressed string.
    char* decompressed = decompress(compressed);

    // Print the compressed string.
    printf("Compressed string: %s\n", compressed);

    // Print the decompressed string.
    printf("Decompressed string: %s\n", decompressed);

    // Free the compressed and decompressed strings.
    free(compressed);
    free(decompressed);

    return 0;
}