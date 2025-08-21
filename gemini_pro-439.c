//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>

#define RED     0
#define YELLOW  1
#define GREEN   2
#define blink(x) (x % 2)

int main(int argc, char *argv[])
{
    int state = GREEN;
    int counter = 0;
    int running = 1;

    struct timeval tv;
    tv.tv_sec = 1;
    tv.tv_usec = 0;

    while (running) {
        switch (state) {
            case RED:
                printf("Red\n");
                if (counter++ > 5) {
                    state = YELLOW;
                    counter = 0;
                }
                break;
            case YELLOW:
                printf("Yellow\n");
                if (counter++ > 2) {
                    state = GREEN;
                    counter = 0;
                }
                break;
            case GREEN:
                printf("Green\n");
                if (counter++ > 10) {
                    state = RED;
                    counter = 0;
                }
                break;
        }

        fflush(stdout);
        select(0, NULL, NULL, NULL, &tv);
    }

    return 0;
}