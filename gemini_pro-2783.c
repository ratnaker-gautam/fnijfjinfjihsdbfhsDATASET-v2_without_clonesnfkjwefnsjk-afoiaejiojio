//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *text;
    int length;
} Text;

Text *create_text(const char *text) {
    Text *t = malloc(sizeof(Text));
    t->length = strlen(text);
    t->text = malloc(t->length + 1);
    strcpy(t->text, text);
    return t;
}

void destroy_text(Text *t) {
    free(t->text);
    free(t);
}

int main() {
    Text *text = create_text("Hello, world!");

    // Count the number of occurrences of each letter in the text.
    int letter_counts[26] = {0};
    for (int i = 0; i < text->length; i++) {
        char c = text->text[i];
        if (c >= 'a' && c <= 'z') {
            letter_counts[c - 'a']++;
        } else if (c >= 'A' && c <= 'Z') {
            letter_counts[c - 'A']++;
        }
    }

    // Find the most frequently occurring letter.
    int max_count = 0;
    char most_frequent_letter = '\0';
    for (int i = 0; i < 26; i++) {
        if (letter_counts[i] > max_count) {
            max_count = letter_counts[i];
            most_frequent_letter = 'a' + i;
        }
    }

    // Print the most frequently occurring letter.
    printf("The most frequently occurring letter in the text is '%c'.\n", most_frequent_letter);

    destroy_text(text);

    return 0;
}