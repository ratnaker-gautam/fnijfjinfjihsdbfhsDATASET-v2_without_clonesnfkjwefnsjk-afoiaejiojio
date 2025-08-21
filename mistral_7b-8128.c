//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 20

typedef struct {
    char word[WORD_LENGTH];
    int score;
} Word;

Word dictionary[MAX_WORDS];
int num_words = 0;

void load_dictionary(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        fprintf(stderr, "Failed to open dictionary file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[100];
    while (fgets(line, sizeof(line), fp)) {
        char *token = strtok(line, " \t\n\r,");
        if (!token) continue;

        int i;
        for (i = 0; i < num_words; i++) {
            if (strcasecmp(token, dictionary[i].word) == 0) {
                fprintf(stderr, "Duplicate word in dictionary: %s\n", token);
                exit(EXIT_FAILURE);
            }
        }

        strcpy(dictionary[num_words].word, token);
        dictionary[num_words].score = (rand() % 5) + 5; // random score between 5 and 10 for simplicity
        num_words++;
    }

    fclose(fp);
}

int main() {
    load_dictionary("dictionary.txt");

    char filename[50];
    printf("Enter filename: ");
    scanf("%s", filename);

    FILE *fp = fopen(filename, "r");
    if (!fp) {
        fprintf(stderr, "Failed to open file: %s\n", filename);
        return EXIT_FAILURE;
    }

    int line_num = 0;
    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        line_num++;
        char *token = strtok(line, " \t\n\r,");
        int total_score = 0;

        while (token) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcasecmp(token, dictionary[i].word) == 0) {
                    total_score += dictionary[i].score;
                    break;
                }
            }

            if (i == num_words) {
                printf("Unknown word: %s in line %d\n", token, line_num);
                continue;
            }

            token = strtok(NULL, " \t\n\r,");
        }

        printf("Line %d: Sentiment score = %d\n", line_num, total_score);
    }

    fclose(fp);
    return EXIT_SUCCESS;
}