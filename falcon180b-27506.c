//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20
#define MAX_CONSPIRACY_LENGTH 100

char words[MAX_WORDS][MAX_WORD_LENGTH];
int num_words;

void load_words(void) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    int i = 0;

    fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error loading words file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        strcpy(words[i], line);
        i++;
        if (i >= MAX_WORDS) {
            break;
        }
    }

    num_words = i;
    fclose(fp);
}

void generate_conspiracy(void) {
    srand(time(NULL));
    int i, j;
    char conspiracy[MAX_CONSPIRACY_LENGTH];

    conspiracy[0] = '\0';
    for (i = 0; i < 5; i++) {
        j = rand() % num_words;
        strcat(conspiracy, words[j]);
        strcat(conspiracy, " ");
    }

    conspiracy[strlen(conspiracy) - 1] = '.';
    printf("%s\n", conspiracy);
}

int main(void) {
    load_words();

    int choice;
    while (1) {
        printf("Enter 1 to generate a new conspiracy theory, or 0 to exit.\n");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        }

        generate_conspiracy();
    }

    return 0;
}