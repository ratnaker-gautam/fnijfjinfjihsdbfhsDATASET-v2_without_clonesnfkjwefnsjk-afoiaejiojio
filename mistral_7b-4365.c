//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_CHAR 256

typedef struct char_freq {
    char c;
    int count;
} char_freq;

void init_char_freq(char_freq *freq) {
    for (int i = 0; i < MAX_CHAR; i++) {
        freq[i].c = (char)i;
        freq[i].count = 0;
    }
}

void count_chars(const char *str, char_freq *freq) {
    for (const char *p = str; *p != '\0'; p++) {
        for (int i = 0; i < MAX_CHAR; i++) {
            if (*p == freq[i].c) {
                freq[i].count++;
                break;
            }
        }
    }
}

void print_freq(char_freq *freq) {
    for (int i = 0; i < MAX_CHAR; i++) {
        if (freq[i].count > 0) {
            printf("\n%c: %d! Oh my, %d occurrences found in the string!", freq[i].c, freq[i].count, freq[i].count);
        }
    }
}

int main() {
    char input_str[100];
    char_freq freq[MAX_CHAR];

    printf("Enter a string: ");
    fgets(input_str, sizeof(input_str), stdin);

    init_char_freq(freq);
    count_chars(input_str, freq);
    print_freq(freq);

    return 0;
}