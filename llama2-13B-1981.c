//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GRATITUDE_STRlen 256
#define GRATITUDE_COUNT 10

typedef struct {
    char name[GRATITUDE_STRlen];
    int amount;
} gratitude;

gratitude gratitudes[GRATITUDE_COUNT];

void init_gratitudes() {
    int i;
    for (i = 0; i < GRATITUDE_COUNT; i++) {
        gratitudes[i].name[0] = '\0';
        gratitudes[i].amount = 0;
    }
}

void add_gratitude(char *name, int amount) {
    int i;
    for (i = 0; i < GRATITUDE_COUNT; i++) {
        if (strlen(gratitudes[i].name) < GRATITUDE_STRlen) {
            strcpy(gratitudes[i].name, name);
            gratitudes[i].amount += amount;
            break;
        }
    }
}

void print_gratitudes() {
    int i;
    for (i = 0; i < GRATITUDE_COUNT; i++) {
        printf("%s: %d\n", gratitudes[i].name, gratitudes[i].amount);
    }
}

int main() {
    init_gratitudes();

    add_gratitude("John", 50);
    add_gratitude("Jane", 20);
    add_gratitude("Bob", 30);
    add_gratitude("Alice", 40);

    print_gratitudes();

    return 0;
}