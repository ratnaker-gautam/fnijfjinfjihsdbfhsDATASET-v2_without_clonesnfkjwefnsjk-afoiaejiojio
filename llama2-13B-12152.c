//LLAMA2-13B DATASET v1.0 Category: Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GRATITUDE_WIDTH 80
#define GRATITUDE_HEIGHT 20

typedef struct {
    char name[20];
    int age;
} person_t;

void draw_gratitude(person_t *people, int num_people) {
    int i, j;
    for (i = 0; i < GRATITUDE_HEIGHT; i++) {
        for (j = 0; j < GRATITUDE_WIDTH; j++) {
            if (i * GRATITUDE_WIDTH + j % GRATITUDE_WIDTH == 0) {
                printf("  ");
            } else {
                printf(" %c", (i * GRATITUDE_WIDTH + j % GRATITUDE_WIDTH) % 2 ? ' ' : '|');
            }
        }
        printf("\n");
    }
    for (i = 0; i < num_people; i++) {
        person_t *person = people + i;
        printf(" %-19s %d", person->name, person->age);
        if (i % 2 == 0) {
            printf("  ");
        } else {
            printf(" |");
        }
        printf("\n");
    }
}

int main() {
    person_t people[10] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 35},
        {"David", 20},
        {"Eve", 25},
        {"Frank", 35},
        {"Grace", 20},
        {"Helen", 30},
        {"Ivan", 35}
    };
    int num_people = sizeof(people) / sizeof(people[0]);
    draw_gratitude(people, num_people);
    return 0;
}