//MISTRAL-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_NAME_LENGTH 20
#define MAX_CODE_LENGTH 6

typedef struct {
    char name[MAX_NAME_LENGTH];
    char code[MAX_CODE_LENGTH];
    int isLost;
} Bag;

void generateRandomBagCode(char code[]) {
    int i;

    for (i = 0; i < MAX_CODE_LENGTH; i++) {
        code[i] = '0' + (rand() % 10);
    }
    code[MAX_CODE_LENGTH] = '\0';
}

void printBags(Bag bags[]) {
    int i;

    printf("Baggage Handling System Status:\n");
    for (i = 0; i < MAX_BAGS; i++) {
        if (!bags[i].isLost) {
            printf("Bag %d: Owner %s, Code %s\n", i + 1, bags[i].name, bags[i].code);
        } else {
            printf("Bag %d: Lost\n", i + 1);
        }
    }
}

int main() {
    srand(time(NULL));
    Bag bags[MAX_BAGS];
    int i;

    for (i = 0; i < MAX_BAGS; i++) {
        generateRandomBagCode(bags[i].code);
        strcpy(bags[i].name, "Passenger Unknown");
        bags[i].isLost = 0;
    }

    while (1) {
        int randomBag = rand() % MAX_BAGS;
        if (bags[randomBag].isLost) continue;

        generateRandomBagCode(bags[randomBag].code);
        strcpy(bags[randomBag].name, "Passenger X-23");
        bags[randomBag].isLost = 1;

        printf("--- NEW BAG LOST EVENT ---\n");
        printBags(bags);
        sleep(5);
    }

    return 0;
}