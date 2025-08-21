//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define NUM_DIGITS     10
#define COLOR_BRIGHT   "\x1b[1m"
#define COLOR_RED      "\x1b[31m"
#define  COLOR_GREEN   "\x1b[32m"

#define DELAY_DENOM    100000

static inline unsigned int my_random() {
        unsigned int r;
        r=rand()%100000;
        while (r<1000)
                r=rand()%100000;
        return r;
}

int main() {
        char num[NUM_DIGITS+4];
        int i, j;
        float f;
        float step;
        time_t start;
        time_t end;
        double dur;
        unsigned int seed;
        float last=0.0;

        srand (time(NULL));
        seed=my_random();
        printf("\e[H\e[J");
        for (j=0; ; j++) {
                step=1.0/(j+1);
                f = j/step;
                if ((f-last) < 0.01) {
                        usleep(1);
                        continue;
                }
                last=f;
                snprintf(num, sizeof(num), "%8.3f", f);
                if ((j%100) == 0) {
                        puts(COLOR_BRIGHT COLOR_RED);
                        printf("F%d=%s\n", j, num);
                        puts("\x1b[0m");
                } else
                if ((j%50) == 0) {
                        puts(COLOR_BRIGHT);
                        printf("F%d=%s\n", j, num);
                        puts("\x1b[0m");
                } else
                if ((j%10) == 0) {
                        printf(COLOR_GREEN);
                }
                printf("F%d=%s\n", j, num);
                printf("\x1b[0m");
                start=time(NULL);
                do {
                        end=time(NULL);
                        dur=difftime(end, start);
                } while (dur < 0.001);
        }
        return 0;
}