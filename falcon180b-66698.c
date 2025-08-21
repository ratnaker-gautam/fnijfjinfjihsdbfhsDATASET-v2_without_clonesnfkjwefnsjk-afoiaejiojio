//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

struct word_entry {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
};

struct word_entry dictionary[MAX_WORDS];
int num_words = 0;

void read_dictionary(FILE *file) {
    char line[80];
    while (fgets(line, sizeof(line), file)) {
        if (num_words >= MAX_WORDS) {
            printf("Dictionary is full.\n");
            break;
        }
        char *token = strtok(line, " ");
        if (token == NULL)
            continue;
        strcpy(dictionary[num_words].english, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Invalid line format: %s\n", line);
            continue;
        }
        strcpy(dictionary[num_words].alien, token);
        num_words++;
    }
}

void translate_sentence(char *sentence) {
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, dictionary[i].english) == 0) {
                printf("%s ", dictionary[i].alien);
                break;
            }
        }
        if (i == num_words) {
            printf("%s ", token);
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    FILE *dict_file = fopen("dictionary.txt", "r");
    if (dict_file == NULL) {
        printf("Cannot open dictionary file.\n");
        return 1;
    }
    read_dictionary(dict_file);
    fclose(dict_file);

    char sentence[80];
    printf("Enter a sentence to translate: ");
    fgets(sentence, sizeof(sentence), stdin);
    translate_sentence(sentence);

    return 0;
}