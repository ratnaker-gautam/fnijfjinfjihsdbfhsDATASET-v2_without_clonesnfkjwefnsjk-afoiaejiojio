//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20
#define MAX_TERMS 100

typedef struct {
    int term;
    int x;
    int y;
} term_t;

void init_screen() {
    system("clear");
    printf("Fibonacci Sequence Visualizer\n");
    printf("Press any key to generate a new sequence...\n");
    getchar();
}

void draw_screen(term_t sequence[], int num_terms) {
    int i;
    printf("\n");
    for (i = 0; i < num_terms; i++) {
        printf("%d ", sequence[i].term);
    }
    printf("\n");
}

void generate_sequence(term_t sequence[], int num_terms) {
    int i;
    sequence[0].term = 0;
    sequence[0].x = rand() % WIDTH;
    sequence[0].y = rand() % HEIGHT;
    sequence[1].term = 1;
    sequence[1].x = sequence[0].x + 1;
    sequence[1].y = sequence[0].y;
    for (i = 2; i < num_terms; i++) {
        sequence[i].term = sequence[i-1].term + sequence[i-2].term;
        sequence[i].x = sequence[i-1].x + 1;
        sequence[i].y = sequence[i-2].y;
    }
}

int main() {
    srand(time(NULL));
    term_t sequence[MAX_TERMS];
    int num_terms = 0;

    while (1) {
        init_screen();
        generate_sequence(sequence, MAX_TERMS);
        draw_screen(sequence, num_terms);
        getchar();
        num_terms = 0;
        while (num_terms < MAX_TERMS && sequence[num_terms].term!= 0) {
            num_terms++;
        }
    }

    return 0;
}