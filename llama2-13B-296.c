//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 0xDEADBEEF

int main() {
    // Initialize book statistics
    int num_pages = 0;
    int num_words = 0;
    int num_sentences = 0;
    int avg_sentence_length = 0;

    // Read book data
    while (1) {
        // Read a page
        char page[100];
        fread(page, 1, 100, stdin);

        // Count words and sentences
        int words = 0;
        int sentences = 0;
        for (int i = 0; i < 100; i++) {
            if (page[i] == ' ' || page[i] == '\t' || page[i] == '\n') {
                sentences++;
            } else {
                words++;
            }
        }

        // Update book statistics
        num_pages++;
        num_words += words;
        num_sentences += sentences;
        avg_sentence_length = (num_words > 0) ? (avg_sentence_length + sentences) / num_words : 0;

        // Check for EOF
        if (feof(stdin)) {
            break;
        }
    }

    // Print book statistics
    printf("Book Statistics:\n");
    printf("  Number of pages: %d\n", num_pages);
    printf("  Number of words: %d\n", num_words);
    printf("  Number of sentences: %d\n", num_sentences);
    printf("  Average sentence length: %d\n", avg_sentence_length);

    return 0;
}