//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 5000
#define MAX_WORD_LENGTH 20

char words[MAX_WORDS][MAX_WORD_LENGTH];
int num_words = 0;

void add_word(char *word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(words[i], word) == 0) {
            return;
        }
    }
    strcpy(words[num_words], word);
    num_words++;
}

int is_bad_word(char *word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(words[i], word) == 0) {
            return 1;
        }
    }
    return 0;
}

int main() {
    char line[1000];
    FILE *file;
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char date_str[80];
    strftime(date_str, 80, "%Y-%m-%d %H:%M:%S", t);

    file = fopen("romeo_and_juliet.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, 1000, file)!= NULL) {
        char *word;
        char *next_word;
        int in_word = 0;
        for (word = line; *word!= '\0'; word++) {
            if (isalpha(*word)) {
                in_word = 1;
            } else if (in_word) {
                in_word = 0;
                word[0] = toupper(word[0]);
                add_word(word);
            }
        }
        if (in_word) {
            word[0] = toupper(word[0]);
            add_word(word);
        }
    }

    fclose(file);

    printf("Firewall activated on %s.\n", date_str);
    printf("Number of bad words found: %d\n", num_words);

    while (1) {
        char input[1000];
        printf("Enter a message: ");
        fgets(input, 1000, stdin);
        if (is_bad_word(input)) {
            printf("Message blocked due to bad word.\n");
        } else {
            printf("Message allowed.\n");
        }
    }

    return 0;
}