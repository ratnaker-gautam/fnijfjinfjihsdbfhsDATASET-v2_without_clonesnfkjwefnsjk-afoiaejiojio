//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: excited
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 50
#define WORD_SIZE 50

typedef struct {
    char word[WORD_SIZE];
    int count;
} Word;

int main() {
    int index = 0;
    int space_found = 0;
    Word word_list[MAX_WORDS] = {0};
    char text[1000] = {0};

    printf("Exciting Word Counter 3000 - Ready to Rock!\n");

    fgets(text, sizeof(text), stdin);

    for (int i = 0; text[i] != '\0'; i++) {
        if (isspace(text[i])) {
            if (space_found) {
                // Store the word if it's not empty
                if (strlen(word_list[index].word) > 0) {
                    word_list[index].count++;
                }
                // Increment index for new word
                index++;
                // Reset space_found flag
                space_found = 0;
            } else {
                // Start of a new word
                if (index > 0) {
                    // Store the previous word
                    if (strlen(word_list[index-1].word) > 0) {
                        word_list[index-1].count++;
                    }
                }
                int j = 0;
                while (text[i] != ' ' && text[i] != '\0') {
                    word_list[index].word[j] = text[i];
                    j++;
                    i++;
                    if (i >= (int) sizeof(text) || text[i] == ' ') {
                        word_list[index].word[j] = '\0';
                        i--;
                        break;
                    }
                }
                // Set space_found flag for the next word
                space_found = 1;
            }
        }
    }

    // Store the last word
    if (strlen(word_list[index].word) > 0) {
        word_list[index].count++;
    }

    printf("Word Count Report:\n");
    for (int i = 0; i < index+1; i++) {
        if (strlen(word_list[i].word) > 0) {
            printf("%s: %d\n", word_list[i].word, word_list[i].count);
        }
    }

    return 0;
}