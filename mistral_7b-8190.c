//MISTRAL-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char symbol[3];
    char name[30];
    int atomic_number;
    int group;
    int period;
    int halogen;
} Atom;

Atom elements[118] = {
    {"H", "Hydrogen", 1, 1, 1, 0},
    {"He", "Helium", 2, 1, 1, 0},
    // Add remaining elements here
};

void print_element(Atom e) {
    printf("%-2s %-10s %5d %5s %5s %s\n", e.symbol, e.name, e.atomic_number,
           e.group > 0 ? "Group" : "", e.period > 0 ? "Period" : "",
           e.halogen ? "Halogen" : "");
}

void print_periodic_table(Atom *elements, int count, int level, int indent) {
    int i;

    for (i = 0; i < count; i++) {
        if (elements[i].period == level) {
            printf("%*s%s\n", indent, "", elements[i].symbol);
            print_element(elements[i]);
            if (elements[i].halogen) {
                print_periodic_table(elements, count, level + 1, indent + 4);
            }
        }
    }
}

void quiz(Atom *elements, int count, int level, int index, int score) {
    int i;
    char guess[3];

    if (index >= count) {
        printf("Quiz completed. Your score is %d.\n", score);
        return;
    }

    printf("\nQuestion %d: What is the element with symbol %s?\n", index + 1, elements[index].symbol);
    scanf("%s", guess);

    if (strcmp(guess, elements[index].symbol) == 0) {
        score++;
    }

    quiz(elements, count, level, index + 1, score);
}

int main() {
    srand(time(NULL));
    int i;

    for (i = 1; i < 118; i++) {
        Atom *e = &elements[i];
        if (i > 2) {
            e->period = i / 18 + 1;
            e->group = i % 18 / 8 + 1;
            if (e->group == 1 || e->group == 18) {
                e->halogen = 1;
            }
        }
    }

    int level = 1, index = 0, score = 0;

    printf("Periodic Table:\n");
    print_periodic_table(elements, 118, level, 0);

    printf("\nQuiz:\n");
    quiz(elements, 118, level, index, score);

    return 0;
}