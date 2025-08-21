//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: surprised
// Surprised Compression Algorithm
// Compile and run without any errors!

#include <stdio.h>
#include <stdlib.h>

#define SURPRISED_MAX_LEN 1024

typedef struct {
    char c;
    int freq;
} SurprisedChar;

typedef struct {
    SurprisedChar chars[SURPRISED_MAX_LEN];
    int len;
} SurprisedString;

void initSurprised(SurprisedString *str) {
    str->len = 0;
    memset(str->chars, 0, sizeof(SurprisedChar) * SURPRISED_MAX_LEN);
}

void addChar(SurprisedString *str, char c) {
    int i = 0;
    while (i < SURPRISED_MAX_LEN && str->chars[i].c != 0) {
        i++;
    }
    if (i == SURPRISED_MAX_LEN) {
        printf("Surprised! String too long!\n");
        return;
    }
    str->chars[i].c = c;
    str->chars[i].freq = 1;
    str->len++;
}

void compress(SurprisedString *str) {
    int i = 0;
    int j = 0;
    int k = 0;
    char c;

    while (i < str->len) {
        c = str->chars[i].c;
        if (c == 'a' || c == 'e' || c == 'o' || c == 'i') {
            // Replace common letters with single-byte encoding
            str->chars[j].c = c;
            str->chars[j].freq = str->chars[i].freq;
            i++;
            j++;
        } else {
            // Keep unique letters unchanged
            str->chars[j].c = c;
            str->chars[j].freq = str->chars[i].freq;
            i++;
        }
        if (j == SURPRISED_MAX_LEN) {
            break;
        }
    }
    // Compress remaining unique letters
    for (; i < str->len; i++) {
        c = str->chars[i].c;
        if (c != 'a' && c != 'e' && c != 'o' && c != 'i') {
            // Keep unique letters unchanged
            str->chars[j].c = c;
            str->chars[j].freq = str->chars[i].freq;
            j++;
        }
    }
    str->len = j;
}

int main() {
    SurprisedString str;
    initSurprised(&str);

    // Add some strings to compress
    addChar(&str, 'a');
    addChar(&str, 'e');
    addChar(&str, 'o');
    addChar(&str, 'i');
    addChar(&str, 'a');
    addChar(&str, 'e');
    addChar(&str, 'o');
    addChar(&str, 'i');

    compress(&str);

    // Print the compressed string
    for (int i = 0; i < str.len; i++) {
        printf("%c", str.chars[i].c);
    }

    return 0;
}