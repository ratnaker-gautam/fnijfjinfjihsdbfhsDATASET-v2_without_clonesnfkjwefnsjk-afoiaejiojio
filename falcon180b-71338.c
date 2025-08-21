//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_CONSPIRACY_LENGTH 50

typedef struct {
    char *name;
    char *description;
} Conspiracy;

Conspiracy conspiracies[MAX_CONSPIRACIES];

void generate_conspiracy(int index) {
    char buffer[MAX_CONSPIRACY_LENGTH];
    int length = rand() % MAX_CONSPIRACY_LENGTH + 1;

    sprintf(buffer, "Conspiracy %d: ", index);

    for (int i = 0; i < length; i++) {
        char c = rand() % 26 + 'A';
        if (c > 'Z') {
            c = rand() % 26 + 'a';
        }
        buffer[i] = c;
    }

    conspiracies[index].name = strdup(buffer);
}

void generate_all_conspiracies() {
    srand(time(NULL));

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_conspiracy(i);
    }
}

void print_conspiracies() {
    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        printf("%s - %s\n", conspiracies[i].name, conspiracies[i].description);
    }
}

int main() {
    generate_all_conspiracies();
    print_conspiracies();

    return 0;
}