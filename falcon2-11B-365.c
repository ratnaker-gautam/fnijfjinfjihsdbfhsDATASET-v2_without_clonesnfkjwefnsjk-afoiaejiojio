//Falcon2-11B DATASET v1.0 Category: Text Summarizer ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char text[100];
    int i, j, count[26], total_words, total_chars, max_chars, max_words, max_char, max_word, min_char, min_word, avg_chars, avg_words, total_unique_chars, total_unique_words;
    char *summary;

    printf("Enter text to summarize: ");
    fgets(text, 100, stdin);
    total_words = strlen(text);
    total_chars = 0;
    for (i = 0; i < total_words; i++) {
        total_chars += strlen(text + i);
    }
    max_chars = total_chars;
    max_words = total_words;
    for (i = 0; i < 26; i++) {
        count[i] = 0;
    }
    for (i = 0; i < total_words; i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            count[text[i] - 'A']++;
        } else if (text[i] >= 'a' && text[i] <= 'z') {
            count[text[i] - 'a']++;
        }
    }
    for (i = 0; i < 26; i++) {
        if (count[i] > 0) {
            min_char = count[i];
            max_char = count[i];
            for (j = 0; j < 26; j++) {
                if (count[j] > max_char) {
                    max_char = count[j];
                }
            }
            for (j = 0; j < 26; j++) {
                if (count[j] < min_char) {
                    min_char = count[j];
                }
            }
        }
    }
    for (i = 0; i < total_words; i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            total_unique_chars++;
        } else if (text[i] >= 'a' && text[i] <= 'z') {
            total_unique_chars++;
        }
    }
    for (i = 0; i < total_words; i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            total_unique_words++;
        } else if (text[i] >= 'a' && text[i] <= 'z') {
            total_unique_words++;
        }
    }
    avg_chars = total_chars / total_words;
    avg_words = total_words / total_unique_chars;
    printf("Text summary: ");
    for (i = 0; i < total_words; i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            summary = (char*)malloc((max_chars + 1) * sizeof(char));
            strcpy(summary, text + i);
            summary[max_chars] = '\0';
            printf("%s ", summary);
        }
    }
    printf("\n");
    return 0;
}