//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 100
#define MAX_WORDS_IN_LINE 20

int main() {
    FILE *input_file = fopen("spam.txt", "r");
    if (input_file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char words[MAX_WORDS_IN_LINE][MAX_LINE_LENGTH];
    int num_words = 0;

    while (fgets(line, MAX_LINE_LENGTH, input_file)) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            words[num_words][strlen(words[num_words])] = word;
            num_words++;
            word = strtok(NULL, " ");
        }
        words[num_words][strlen(words[num_words])] = '\0';
    }

    fclose(input_file);

    int i;
    for (i = 0; i < num_words; i++) {
        int spam_count = 0;
        int ham_count = 0;
        for (int j = 0; j < strlen(words[i]); j++) {
            if (islower(words[i][j]) || isdigit(words[i][j])) {
                spam_count++;
            } else if (isupper(words[i][j])) {
                ham_count++;
            }
        }
        if (spam_count >= 10 && ham_count <= 2) {
            printf("%s is a spam.\n", words[i]);
        } else {
            printf("%s is a ham.\n", words[i]);
        }
    }

    return 0;
}