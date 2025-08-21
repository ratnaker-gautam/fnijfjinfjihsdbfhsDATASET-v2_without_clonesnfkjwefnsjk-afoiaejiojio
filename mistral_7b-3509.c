//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void capitalize_first_letter(char *str) {
    if (strlen(str) > 0) {
        str[0] = toupper(str[0]);
    }
}

void print_gratitude_message(char *name) {
    printf("\nWe are grateful for your contribution,\n");
    printf("    %s,\n", name);
    printf("and we appreciate your hard work.\n");
}

int main(int argc, char *argv[]) {
    char input[MAX_LENGTH];
    char *token;
    int word_count = 0;

    if (argc < 2) {
        printf("Please provide a text file as an argument.\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Unable to open file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(input, MAX_LENGTH, file)) {
        token = strtok(input, " .,\n");
        while (token != NULL) {
            word_count++;
            capitalize_first_letter(token);
            print_gratitude_message(token);
            token = strtok(NULL, " .,\n");
        }
    }

    fclose(file);

    printf("Total number of words processed: %d\n", word_count);

    return 0;
}