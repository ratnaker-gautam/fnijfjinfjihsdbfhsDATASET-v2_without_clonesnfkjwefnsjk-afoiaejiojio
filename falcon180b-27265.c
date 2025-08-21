//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20

struct conspiracy {
    char name[MAX_WORD_LENGTH];
    char description[MAX_WORDS * MAX_WORD_LENGTH];
};

struct conspiracy generate_conspiracy(void) {
    struct conspiracy c;
    c.name[0] = '\0';
    c.description[0] = '\0';

    // Generate random name
    int name_length = rand() % (MAX_WORD_LENGTH - 3) + 3;
    for (int i = 0; i < name_length; i++) {
        c.name[i] = rand() % 26 + 'a';
    }
    c.name[name_length] = '\0';

    // Generate random description
    int description_length = rand() % (MAX_WORDS * MAX_WORD_LENGTH - 10) + 10;
    for (int i = 0; i < description_length; i++) {
        c.description[i] = rand() % 26 + 'a';
    }
    c.description[description_length] = '\0';

    return c;
}

int main(void) {
    srand(time(NULL));

    int num_conspiracies = rand() % MAX_CONSPIRACIES + 1;
    struct conspiracy conspiracies[MAX_CONSPIRACIES];

    for (int i = 0; i < num_conspiracies; i++) {
        conspiracies[i] = generate_conspiracy();
        printf("Conspiracy #%d:\n", i + 1);
        printf("Name: %s\n", conspiracies[i].name);
        printf("Description: %s\n", conspiracies[i].description);
        printf("\n");
    }

    return 0;
}