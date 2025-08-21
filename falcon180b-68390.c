//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 100

struct word {
    char *english;
    char *alien;
};

int main() {
    FILE *dict_file;
    struct word *word_list;
    int num_words;

    // Open the dictionary file
    dict_file = fopen("dictionary.txt", "r");
    if (dict_file == NULL) {
        printf("Error: Could not open dictionary file.\n");
        return 1;
    }

    // Count the number of words in the dictionary file
    num_words = 0;
    while (fscanf(dict_file, "%s\n", NULL)!= EOF) {
        num_words++;
    }
    rewind(dict_file);

    // Allocate memory for the word list
    word_list = malloc(num_words * sizeof(struct word));
    if (word_list == NULL) {
        printf("Error: Could not allocate memory for word list.\n");
        fclose(dict_file);
        return 1;
    }

    // Read the words from the dictionary file and store them in the word list
    int i = 0;
    while (fscanf(dict_file, "%s\n", word_list[i].english)!= EOF) {
        word_list[i].alien = malloc(MAX_WORD_SIZE * sizeof(char));
        if (word_list[i].alien == NULL) {
            printf("Error: Could not allocate memory for alien word.\n");
            for (int j = 0; j < i; j++) {
                free(word_list[j].english);
                free(word_list[j].alien);
            }
            fclose(dict_file);
            free(word_list);
            return 1;
        }
        i++;
    }
    fclose(dict_file);

    // Prompt the user for input
    printf("Enter a sentence to translate:\n");
    char input[1000];
    fgets(input, 1000, stdin);

    // Translate the input sentence
    char *token = strtok(input, " ");
    while (token!= NULL) {
        int found = 0;
        for (int i = 0; i < num_words; i++) {
            if (strcmp(token, word_list[i].english) == 0) {
                printf("%s ", word_list[i].alien);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s ", token);
        }
        token = strtok(NULL, " ");
    }
    printf("\n");

    // Free memory allocated for the word list
    for (int i = 0; i < num_words; i++) {
        free(word_list[i].english);
        free(word_list[i].alien);
    }
    free(word_list);

    return 0;
}