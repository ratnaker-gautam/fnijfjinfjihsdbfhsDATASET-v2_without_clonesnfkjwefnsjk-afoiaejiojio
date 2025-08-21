//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

int main() {
    char *phonebook[10];
    int i, j, k;
    char name[50];
    char number[10];

    // Initialize phonebook with random entries
    for (i = 0; i < 10; i++) {
        phonebook[i] = (char *)malloc(50 * sizeof(char));
        sprintf(phonebook[i], "Person %d", i + 1);
    }

    // Add some puzzling elements to the phonebook
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            if (i == j) continue;
            strcat(phonebook[i], " has a secret crush on ");
            strcat(phonebook[i], phonebook[j]);
        }
    }

    // Add a hidden message to the phonebook
    for (i = 0; i < 10; i++) {
        if (strstr(phonebook[i], "42") != NULL) {
            strcpy(number, "The answer to life, the universe, and everything is ");
            strcat(number, phonebook[i]);
            break;
        }
    }

    // Shuffle the phonebook
    for (i = 0; i < 10; i++) {
        k = rand() % 10;
        strcpy(phonebook[i], phonebook[k]);
    }

    // Print the phonebook in a puzzling way
    for (i = 0; i < 10; i++) {
        printf("%s %s\n", phonebook[i], i == 0 ? "is the first person in the phonebook" : "is not the first person in the phonebook");
    }

    // Add a final puzzling element to the program
    printf("The hidden message in the phonebook is: %s\n", number);

    return 0;
}