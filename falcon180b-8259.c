//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_WORDS_PER_CONSPIRACY 10
#define MAX_WORD_LENGTH 15

typedef struct {
    char words[MAX_WORDS_PER_CONSPIRACY][MAX_WORD_LENGTH];
    int num_words;
} Conspiracy;

void generate_random_conspiracy(Conspiracy* conspiracy) {
    srand(time(NULL));

    conspiracy->num_words = rand() % MAX_WORDS_PER_CONSPIRACY + 1;

    for (int i = 0; i < conspiracy->num_words; i++) {
        char word[MAX_WORD_LENGTH];
        int length = rand() % MAX_WORD_LENGTH + 1;

        for (int j = 0; j < length; j++) {
            word[j] = rand() % 26 + 'A';
        }

        strcpy(conspiracy->words[i], word);
    }
}

void print_conspiracy(const Conspiracy* conspiracy) {
    printf("The %s is a ", conspiracy->words[0]);

    for (int i = 1; i < conspiracy->num_words; i++) {
        printf("%s by the %s to ", conspiracy->words[i], conspiracy->words[i - 1]);
    }

    printf("control the world!\n");
}

int main() {
    Conspiracy conspiracies[MAX_CONSPIRACIES];

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_random_conspiracy(&conspiracies[i]);
    }

    int choice;

    do {
        printf("Enter the number of the conspiracy you want to hear: ");
        scanf("%d", &choice);

        if (choice >= 0 && choice < MAX_CONSPIRACIES) {
            print_conspiracy(&conspiracies[choice]);
        } else {
            printf("Invalid choice.\n");
        }

        printf("Do you want to hear another conspiracy? (y/n): ");
        scanf(" %c", &choice);
    } while (choice == 'y' || choice == 'Y');

    return 0;
}