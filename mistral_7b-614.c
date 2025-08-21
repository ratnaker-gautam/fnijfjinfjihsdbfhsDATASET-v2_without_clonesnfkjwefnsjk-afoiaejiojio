//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>
#include <math.h>

#define MAX_BELLY_BUTTONS 100
#define BUTTON_RADIUS 1.5
#define STOMACH_SIZE 50.0

typedef struct {
    double x, y;
} belly_button;

void generate_belly_buttons(belly_button buttons[MAX_BELLY_BUTTONS]) {
    int i;
    double theta;

    for (i = 0; i < MAX_BELLY_BUTTONS; i++) {
        theta = (2 * M_PI * i) / MAX_BELLY_BUTTONS;
        buttons[i].x = STOMACH_SIZE / 2 + BUTTON_RADIUS * cos(theta);
        buttons[i].y = STOMACH_SIZE / 2 + BUTTON_RADIUS * sin(theta);
    }
}

void print_belly_buttons(belly_button buttons[MAX_BELLY_BUTTONS]) {
    int i;

    printf("Once upon a time, in a land of belly buttons,\n");
    printf("Lived %d little belly buttons, so neat and so round,\n", MAX_BELLY_BUTTONS);

    for (i = 0; i < MAX_BELLY_BUTTONS; i++) {
        printf("\nButton %d, so plump and so fair,\n", i + 1);
        printf("Lived at (%f, %f).\n", buttons[i].x, buttons[i].y);
    }
}

int main() {
    belly_button belly_buttons[MAX_BELLY_BUTTONS];

    srand(time(NULL));

    printf("Long, long ago, in a belly far, far away,\n");
    printf("Lived a belly, so jolly and round,\n");

    generate_belly_buttons(belly_buttons);

    printf("\nOne day, the belly buttons started to battle,\n");
    printf("For the title of the Belly-Button Champion,\n");

    int winner = rand() % MAX_BELLY_BUTTONS;

    printf("\nAnd the winner is... Button %d!\n", winner + 1);

    print_belly_buttons(belly_buttons);

    return 0;
}