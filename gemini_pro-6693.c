//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: Claude Shannon
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Shannon-Fano encoding table
static const char *codetable[] = {
    "0", "10", "110", "1110", "11110", "11111"
};

// Shannon-Fano encoding function
static void encode(int *freq, int n, char *code) {
    // Sort the frequencies in decreasing order
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (freq[i] < freq[j]) {
                int tmp = freq[i];
                freq[i] = freq[j];
                freq[j] = tmp;
            }
        }
    }

    // Calculate the prefix codes
    char prefix[n];
    for (int i = 0; i < n; i++) {
        prefix[i] = code[i];
    }

    for (int i = 1; i < n; i++) {
        for (int j = i; j > 0; j--) {
            if (prefix[j - 1] > prefix[j]) {
                char tmp = prefix[j - 1];
                prefix[j - 1] = prefix[j];
                prefix[j] = tmp;
            }
        }

        for (int j = i; j < n; j++) {
            prefix[j] = prefix[j - 1] + 1;
        }
    }

    // Encode the symbols
    for (int i = 0; i < n; i++) {
        printf("%c: %s\n", 'a' + i, prefix[i]);
    }
}

int main() {
    // The frequencies of the symbols
    int freq[] = { 5, 4, 3, 2, 1 };
    int n = sizeof(freq) / sizeof(freq[0]);

    // The Shannon-Fano code
    char code[n];
    for (int i = 0; i < n; i++) {
        code[i] = '0';
    }

    // Encode the symbols
    encode(freq, n, code);

    return 0;
}