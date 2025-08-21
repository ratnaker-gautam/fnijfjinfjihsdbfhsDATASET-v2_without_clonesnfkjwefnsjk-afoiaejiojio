//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WORD_SIZE 50
#define DICTIONARY_SIZE 1000

char dict[DICTIONARY_SIZE][WORD_SIZE];
int dict_len;

int is_valid_word(char *word) {
    for (int i = 0; i < dict_len; i++)
        if (!strcmp(dict[i], word)) return 1;
    return 0;
}

void load_dict() {
    FILE *fp = fopen("dictionary.txt", "r");
    if (!fp) {
        fprintf(stderr, "Error: Could not open dictionary file\n");
        exit(1);
    }

    char line[WORD_SIZE];
    while (fgets(line, WORD_SIZE, fp)) {
        size_t len = strlen(line);
        if (len > WORD_SIZE - 1) continue;
        strcpy(dict[dict_len++], line);
    }

    fclose(fp);
}

int main() {
    char str[1024];
    int len;
    load_dict();

    while (1) {
        printf("Enter word to check or type 'exit' to quit: ");
        fgets(str, sizeof(str), stdin);

        len = strlen(str);
        if (str[len - 1] == '\n') str[len - 1] = '\0';

        if (strcmp(str, "exit") == 0) break;

        if (is_valid_word(str)) {
            printf("%s is a valid word.\n", str);
        } else {
            printf("%s is not a valid word.\n", str);
        }
    }

    return 0;
}