//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 500
#define MAX_CONSPIRACIES 50

typedef struct {
    char *word1;
    char *word2;
    char *conjunction;
} Conspiracy;

Conspiracy conspiracies[MAX_CONSPIRACIES];
char words[MAX_WORDS][50];
int num_words = 0;
int num_conspiracies = 0;

void generate_conspiracies() {
    FILE *file;
    char line[100];
    int i;

    file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open words.txt\n");
        exit(1);
    }

    while (fgets(line, 100, file)!= NULL) {
        strcpy(words[num_words], line);
        num_words++;
    }

    fclose(file);

    srand(time(NULL));

    for (i = 0; i < MAX_CONSPIRACIES; i++) {
        if (num_words < 3) {
            break;
        }

        int index1 = rand() % num_words;
        int index2 = rand() % num_words;

        while (index1 == index2) {
            index2 = rand() % num_words;
        }

        strcpy(conspiracies[num_conspiracies].word1, words[index1]);
        strcpy(conspiracies[num_conspiracies].word2, words[index2]);

        switch (rand() % 3) {
        case 0:
            strcpy(conspiracies[num_conspiracies].conjunction, " and ");
            break;
        case 1:
            strcpy(conspiracies[num_conspiracies].conjunction, " or ");
            break;
        case 2:
            strcpy(conspiracies[num_conspiracies].conjunction, " with ");
            break;
        }

        num_conspiracies++;
    }
}

int main() {
    generate_conspiracies();

    int choice;
    do {
        printf("Enter 1 to generate a new conspiracy theory, 0 to exit:\n");
        scanf("%d", &choice);

        if (choice == 1) {
            int index = rand() % num_conspiracies;
            printf("%s %s %s\n", conspiracies[index].word1, conspiracies[index].conjunction, conspiracies[index].word2);
        }
    } while (choice!= 0);

    return 0;
}