//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_THEORIES 100
#define MAX_THEORY_LENGTH 100
#define MAX_NAMES 1000
#define MAX_NAME_LENGTH 20

typedef struct {
    char text[MAX_THEORY_LENGTH];
    int length;
} Theory;

Theory theories[MAX_THEORIES];
int num_theories = 0;

char names[MAX_NAMES][MAX_NAME_LENGTH];
int num_names = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAX_NAMES; i++) {
        sprintf(names[i], "Name %d", i+1);
    }
}

void generate_theory() {
    int theory_length = rand() % MAX_THEORY_LENGTH + 1;
    theories[num_theories].length = theory_length;
    for (int i = 0; i < theory_length; i++) {
        char c = rand() % 26 + 'a';
        if (isupper(c)) {
            c += 'A' - 'a';
        }
        theories[num_theories].text[i] = c;
    }
    num_theories++;
}

void print_theory(int index) {
    printf("Theory #%d:\n", index+1);
    printf("%s\n", theories[index].text);
}

int main() {
    init();
    int num_theories_to_generate = rand() % 10 + 1;
    for (int i = 0; i < num_theories_to_generate; i++) {
        generate_theory();
    }
    printf("Number of theories generated: %d\n", num_theories);
    for (int i = 0; i < num_theories; i++) {
        print_theory(i);
    }
    return 0;
}