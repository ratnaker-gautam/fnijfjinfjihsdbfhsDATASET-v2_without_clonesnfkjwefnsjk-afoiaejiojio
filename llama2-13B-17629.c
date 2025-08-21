//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024
#define REPEAT_THRESHOLD 5

void optimize_text(char *text) {
    int i, j, repeat_count;
    char *ptr, *next_ptr;

    // 1. Remove consecutive whitespace characters
    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ' && text[i - 1] == ' ') {
            text[i] = '\0';
        }
    }

    // 2. Remove leading and trailing whitespace
    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ' && i == 0) {
            text[i] = '\0';
        } else if (text[i] == ' ' && i == strlen(text) - 1) {
            text[i] = '\0';
        }
    }

    // 3. Remove duplicate words
    for (i = 0; text[i] != '\0'; i++) {
        repeat_count = 0;
        for (j = i + 1; j < strlen(text); j++) {
            if (text[j] == text[i] && repeat_count < REPEAT_THRESHOLD) {
                repeat_count++;
            } else {
                break;
            }
        }
        if (repeat_count >= REPEAT_THRESHOLD) {
            text[i] = '\0';
        }
    }

    // 4. Compress repeated words
    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] != ' ' && text[i - 1] == ' ') {
            ptr = &text[i];
            next_ptr = strchr(ptr, ' ');
            if (next_ptr != NULL) {
                *next_ptr = '\0';
                strcat(text, ptr);
            }
        }
    }
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog";
    optimize_text(text);
    printf("%s\n", text);
    return 0;
}