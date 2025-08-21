//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define MAX_CHAR 256
#define LINE_LENGTH 100
#define FILE_NAME "poem.txt"

bool is_vowel(char c) {
    switch (tolower(c)) {
        case 'a':
        case 'e':
        case 'i':
        case 'o':
        case 'u':
            return true;
        default:
            return false;
    }
}

void generate_word(char *word, int len) {
    int i;
    for (i = 0; i < len; i++) {
        word[i] = 'a' + rand() % 26;
        if (is_vowel(word[i]))
            word[i] = toupper(word[i]);
    }
    word[len] = '\0';
}

int main() {
    FILE *file;
    char text[MAX_CHAR];
    char word[LINE_LENGTH];
    int i, j, k, len;
    int lines = 5;

    srand(time(NULL));

    file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    for (i = 0; i < lines; i++) {
        fprintf(file, "\n");
        for (j = 0; j < LINE_LENGTH; j++) {
            if (j % 5 == 0) {
                generate_word(word, rand() % 10 + 3);
                len = strlen(word);
                for (k = 0; k < len / 2; k++) {
                    char temp = word[k];
                    word[k] = word[len - k - 1];
                    word[len - k - 1] = temp;
                }
            }
            text[j] = word[j % strlen(word)];
        }
        fprintf(file, "%s", text);
        memset(text, 0, MAX_CHAR);
    }

    fclose(file);

    printf("Poem generated and saved to %s.\n", FILE_NAME);

    return EXIT_SUCCESS;
}