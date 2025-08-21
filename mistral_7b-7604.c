//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 256
#define MAX_WORDS 50

void process_line(char line[]) {
    char words[MAX_WORDS][MAX_LINE];
    int num_words = 0;

    char *token = strtok(line, " \t\n\r.,;:!?");

    while (token != NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Error: Too many words in a line.\n");
            return;
        }

        strcpy(words[num_words], token);
        num_words++;

        token = strtok(NULL, " \t\n\r.,;:!?");
    }

    for (int i = 0; i < num_words; i++) {
        int len = strlen(words[i]);

        for (int j = 0; j < len; j++) {
            if (isalpha(words[i][j])) {
                int index = j;
                char letter = tolower(words[i][j]);

                if (j > 0 && (isdigit(words[i][j-1]) || words[i][j-1] == '_')) {
                    words[i][index] = toupper(letter);
                }
            }
        }
    }

    printf("Processed words: ");

    for (int i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }

    printf("\n");
}

int main() {
    char line[MAX_LINE];

    while (1) {
        printf("Enter a line (type 'quit' to exit): ");
        fgets(line, MAX_LINE, stdin);

        if (strcmp(line, "quit\n") == 0) {
            break;
        }

        process_line(line);
    }

    return 0;
}