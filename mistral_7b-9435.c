//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ELITE_COUNT 14
#define CONSPIRACY_CODE_LENGTH 23

typedef struct Elite {
    char name[20];
    int age;
    int id;
} Elite;

Elite elites[ELITE_COUNT] = {
    {"The Rock", 48, 1},
    {"Oprah Winfrey", 66, 2},
    {"Bill Gates", 65, 3},
    {"Jeff Bezos", 57, 4},
    {"Elon Musk", 50, 5},
    {"Mark Zuckerberg", 37, 6},
    {"Warren Buffett", 90, 7},
    {"Jim Carrey", 58, 8},
    {"Tom Hanks", 63, 9},
    {"Ellen DeGeneres", 62, 10},
    {"Leonardo DiCaprio", 46, 11},
    {"Beyoncé", 39, 12},
    {"Drake", 34, 13},
};

char conspiracy_codes[CONSPIRACY_CODE_LENGTH];

void generate_conspiracy_code(void) {
    int i, j, k;
    int elite_index;
    char code_char;

    srand(time(NULL));

    for (i = 0; i < CONSPIRACY_CODE_LENGTH; i++) {
        code_char = 'A' + (rand() % 26);
        conspiracy_codes[i] = code_char;
    }

    elite_index = rand() % ELITE_COUNT;

    for (i = 0; i < ELITE_COUNT; i++) {
        if (elites[i].id == elite_index) {
            for (j = 0; j < CONSPIRACY_CODE_LENGTH; j++) {
                for (k = 0; k < ELITE_COUNT; k++) {
                    if (elites[k].id != elite_index && elites[k].age > 40) {
                        if (conspiracy_codes[j] == elites[k].name[0]) {
                            conspiracy_codes[j] = elites[i].name[rand() % strlen(elites[i].name)];
                            break;
                        }
                    }
                }
            }
            break;
        }
    }
}

void print_conspiracy_code(void) {
    int i;

    printf("The conspiracy code is: ");
    for (i = 0; i < CONSPIRACY_CODE_LENGTH; i++) {
        printf("%c", conspiracy_codes[i]);
    }
    printf("\n");
}

int main() {
    generate_conspiracy_code();
    print_conspiracy_code();

    return 0;
}