//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 50

struct fortune {
    char text[80];
};

void init_fortunes(struct fortune fortunes[]) {
    int i;
    for (i = 0; i < MAX_FORTUNES; i++) {
        fortunes[i].text[0] = '\0';
    }
}

void add_fortune(struct fortune fortunes[], char* new_fortune) {
    int i;
    for (i = 0; i < MAX_FORTUNES; i++) {
        if (fortunes[i].text[0] == '\0') {
            strcpy(fortunes[i].text, new_fortune);
            return;
        }
    }
}

void print_fortune(struct fortune fortune) {
    printf("%s\n", fortune.text);
}

int main() {
    srand(time(NULL));

    struct fortune fortunes[MAX_FORTUNES];
    init_fortunes(fortunes);

    add_fortune(fortunes, "You will meet a tall, dark stranger.");
    add_fortune(fortunes, "A financial windfall is in your future.");
    add_fortune(fortunes, "Beware of the Ides of March.");

    int num_fortunes = rand() % MAX_FORTUNES + 1;

    printf("Welcome to the Automated Fortune Teller!\n");
    printf("I will tell you %d fortunes.\n", num_fortunes);

    int i;
    for (i = 0; i < num_fortunes; i++) {
        int fortune_index = rand() % MAX_FORTUNES;
        while (fortunes[fortune_index].text[0] == '\0') {
            fortune_index = (fortune_index + 1) % MAX_FORTUNES;
        }
        print_fortune(fortunes[fortune_index]);
    }

    return 0;
}