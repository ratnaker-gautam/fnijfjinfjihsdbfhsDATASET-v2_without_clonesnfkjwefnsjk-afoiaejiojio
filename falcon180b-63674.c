//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_LENGTH 20

char words[MAX_WORDS][MAX_LENGTH];
int num_words;

void load_words() {
    FILE *fp;
    char line[MAX_LENGTH];
    char *word;

    fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error loading words file.\n");
        exit(1);
    }

    num_words = 0;
    while (fgets(line, MAX_LENGTH, fp)!= NULL) {
        word = strtok(line, " \t\n\r");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Too many words in file.\n");
                exit(1);
            }
            strcpy(words[num_words], word);
            num_words++;
            word = strtok(NULL, " \t\n\r");
        }
    }

    fclose(fp);
}

void generate_theory() {
    srand(time(NULL));
    int i, j, len;

    printf("Random Conspiracy Theory:\n");
    for (i = 0; i < 5; i++) {
        len = rand() % MAX_LENGTH + 1;
        for (j = 0; j < len; j++) {
            printf("%c", words[rand() % num_words][j]);
        }
        printf(" ");
    }
    printf("\n");
}

int main() {
    load_words();
    generate_theory();

    return 0;
}