//LLAMA2-13B DATASET v1.0 Category: Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 100
#define STEPS 10000

typedef struct {
    int x;
    int y;
} step_t;

step_t init_step(void) {
    step_t s;
    s.x = rand() % N;
    s.y = rand() % N;
    return s;
}

void take_step(step_t *s) {
    int dir = rand() % 4;
    switch (dir) {
        case 0:
            s->x += 1;
            break;
        case 1:
            s->x -= 1;
            break;
        case 2:
            s->y += 1;
            break;
        case 3:
            s->y -= 1;
            break;
    }
}

void walk(step_t *s, int steps) {
    for (int i = 0; i < steps; i++) {
        take_step(s);
    }
}

void print_stats(step_t *s, int steps) {
    int x = s->x;
    int y = s->y;
    int dist = sqrt(x * x + y * y);
    double mean_x = (x / steps) * 100;
    double mean_y = (y / steps) * 100;
    double var_x = (x * x / steps) * 100 - mean_x * mean_x;
    double var_y = (y * y / steps) * 100 - mean_y * mean_y;
    double std_dev_x = sqrt(var_x);
    double std_dev_y = sqrt(var_y);
    printf("Walk of %d steps: mean x = %f, mean y = %f, std dev x = %f, std dev y = %f\n", steps, mean_x, mean_y, std_dev_x, std_dev_y);
}

int main() {
    srand(time(NULL));
    step_t s = init_step();
    walk(&s, STEPS);
    print_stats(&s, STEPS);
    return 0;
}