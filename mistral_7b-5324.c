//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define SMILES_COUNT 6

typedef struct Smile {
    char *smile_text;
    int smile_length;
} Smile;

Smile smiles[SMILES_COUNT] = {
    {":-)", 3},
    {":-D", 3},
    {":)", 1},
    {":(", 1},
    {":-/", 3},
    {";)", 2}
};

void print_smile(Smile *smile) {
    for (int i = 0; i < smile->smile_length; i++) {
        putchar(smile->smile_text[i]);
    }
}

void process_line(char *line) {
    int line_length = strlen(line);
    for (int i = 0; i < SMILES_COUNT; i++) {
        for (int j = 0; j <= line_length - smiles[i].smile_length; j++) {
            int k;
            for (k = 0; k < smiles[i].smile_length; k++) {
                if (line[j + k] != smiles[i].smile_text[k]) {
                    break;
                }
            }
            if (k == smiles[i].smile_length) {
                print_smile(&smiles[i]);
                for (int l = 0; l < k; l++) {
                    putchar(line[j + l]);
                }
                j += smiles[i].smile_length;
                break;
            }
        }
    }
    putchar('\n');
}

int main() {
    char input_line[MAX_LINE_LENGTH];

    puts("Welcome to Text Smile!\n");
    puts("Type some text and press Enter to see the smiles!\n");

    while (fgets(input_line, MAX_LINE_LENGTH, stdin) != NULL) {
        process_line(input_line);
    }

    return 0;
}