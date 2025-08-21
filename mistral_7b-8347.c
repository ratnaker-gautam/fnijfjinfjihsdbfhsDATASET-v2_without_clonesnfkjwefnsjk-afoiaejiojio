//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CHAR 256
#define MAX_WORDS 100
#define MAX_LENGTH 100

char input[MAX_LENGTH];
char words[MAX_WORDS][MAX_LENGTH];
char *token;

void process_text() {
    int i = 0, j = 0;
    int num_words = 0;
    char temp_word[MAX_LENGTH];

    printf("\n[RADIO ACTIVATED]\n[static]\n[SSS]\n");

    while (fgets(input, sizeof(input), stdin) != NULL) {
        token = strtok(input, " .,\n");
        while (token != NULL) {
            strcpy(temp_word, token);
            for (i = 0; temp_word[i] != '\0'; i++) {
                if (isalpha(temp_word[i])) {
                    temp_word[i] = toupper(temp_word[i]);
                }
            }
            strcpy(words[num_words], temp_word);
            num_words++;
            token = strtok(NULL, " .,\n");
        }

        for (i = 0; i < num_words; i++) {
            for (j = 0; j < i; j++) {
                if (strcmp(words[i], words[j]) == 0) {
                    printf("[ALERT] [DUPLICATE FOUND: %s]\n", words[i]);
                    num_words--;
                    i--;
                    break;
                }
            }
            printf("[DATA] %s\n", words[i]);
        }

        printf("\n[SILENCE]\n");
    }
}

int main() {
    process_text();
    return 0;
}