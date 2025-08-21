//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: peaceful
#include <stdio.h>
#include <string.h>

#define MAX_STR_LEN 1024

typedef struct {
    char *str;
    int len;
} string_t;

int main() {
    string_t strs[MAX_STR_LEN];
    int num_strs = 0;

    // Read the strings from the user.
    while (1) {
        char str[MAX_STR_LEN];
        printf("Enter a string (or press enter to finish): ");
        fgets(str, MAX_STR_LEN, stdin);

        // Check if the user pressed enter.
        if (str[0] == '\n') {
            break;
        }

        // Store the string in the array of strings.
        strs[num_strs].str = strdup(str);
        strs[num_strs].len = strlen(str);
        num_strs++;
    }

    // Compress the strings.
    for (int i = 0; i < num_strs; i++) {
        // Count the number of times each character appears in the string.
        int char_counts[256];
        for (int j = 0; j < 256; j++) {
            char_counts[j] = 0;
        }
        for (int j = 0; j < strs[i].len; j++) {
            char_counts[strs[i].str[j]]++;
        }

        // Build the compressed string.
        char compressed_str[MAX_STR_LEN];
        int compressed_len = 0;
        for (int j = 0; j < 256; j++) {
            if (char_counts[j] > 0) {
                compressed_str[compressed_len++] = j;
                compressed_str[compressed_len++] = char_counts[j];
            }
        }

        // Store the compressed string in the array of strings.
        strs[i].str = realloc(strs[i].str, compressed_len + 1);
        memcpy(strs[i].str, compressed_str, compressed_len);
        strs[i].len = compressed_len;
    }

    // Print the compressed strings.
    for (int i = 0; i < num_strs; i++) {
        printf("Compressed string: %s\n", strs[i].str);
    }

    // Free the memory allocated for the strings.
    for (int i = 0; i < num_strs; i++) {
        free(strs[i].str);
    }

    return 0;
}