//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct {
    char english[50];
    char alien[50];
} Word;

int main() {
    FILE *dict;
    char line[100];
    int count = 0;
    Word words[MAX_WORDS];

    dict = fopen("dictionary.txt", "r");
    if (dict == NULL) {
        printf("Error: Could not open dictionary file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), dict)!= NULL) {
        if (count >= MAX_WORDS) {
            printf("Error: Dictionary is too large.\n");
            fclose(dict);
            return 1;
        }
        words[count].english[strcspn(line, "\t")] = '\0';
        words[count].alien[strcspn(line+strspn(line, "\t"), "\n")] = '\0';
        count++;
    }

    fclose(dict);

    char input[100];
    printf("Enter a sentence to translate:\n");
    fgets(input, sizeof(input), stdin);

    char *token = strtok(input, ",.?!");
    while (token!= NULL) {
        int i;
        for (i = 0; i < count; i++) {
            if (strcmp(token, words[i].english) == 0) {
                printf("%s ", words[i].alien);
                break;
            }
        }
        if (i == count) {
            printf("Unknown word: %s\n", token);
        }
        token = strtok(NULL, ",.?!");
    }

    return 0;
}