//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_TIMES 100
#define GREEN 0
#define RED 1
#define YELLOW 2
#define WHITE 3
#define OFF 4

typedef struct {
    int state;
    int color;
} StateColor;

int get_next_color(int current_color, int current_time) {
    // Define a time-based color sequence
    static StateColor color_sequence[MAX_TIMES] = {
        {GREEN, WHITE},
        {GREEN, GREEN},
        {GREEN, RED},
        {GREEN, YELLOW},
        {GREEN, WHITE},
        {RED, RED},
        {RED, WHITE},
        {RED, RED},
        {RED, YELLOW},
        {RED, WHITE},
        {YELLOW, YELLOW},
        {YELLOW, WHITE},
        {YELLOW, YELLOW},
        {YELLOW, RED},
        {YELLOW, WHITE},
        {WHITE, WHITE},
        {WHITE, WHITE},
        {WHITE, WHITE},
        {WHITE, WHITE},
        {WHITE, WHITE},
        {OFF, OFF},
        {OFF, OFF},
        {OFF, OFF},
        {OFF, OFF},
    };

    int color_index = current_time % MAX_TIMES;
    return color_sequence[color_index].color;
}

void set_state(int new_state) {
    if (new_state == GREEN) {
        printf("The Green Light is On!\n");
    } else if (new_state == RED) {
        printf("The Red Light is On!\n");
    } else if (new_state == YELLOW) {
        printf("The Yellow Light is On!\n");
    } else if (new_state == WHITE) {
        printf("The White Light is On!\n");
    } else {
        printf("The Light is Off!\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    int current_color = GREEN;
    int current_time = 0;

    while (1) {
        set_state(current_color);
        current_time++;

        current_color = get_next_color(current_color, current_time);
        set_state(current_color);
        current_time++;
    }

    return 0;
}