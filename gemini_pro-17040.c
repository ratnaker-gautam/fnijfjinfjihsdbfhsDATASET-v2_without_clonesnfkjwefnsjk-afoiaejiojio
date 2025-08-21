//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NS_GREEN 1
#define NS_YELLOW 2
#define NS_RED 3
#define EW_GREEN 4
#define EW_YELLOW 5
#define EW_RED 6

int main() {
    int ns = NS_RED;
    int ew = EW_GREEN;

    while (1) {
        switch (ns) {
            case NS_RED:
                printf("NS: RED\n");
                usleep(500000);
                ns = NS_GREEN;
                break;
            case NS_GREEN:
                printf("NS: GREEN\n");
                usleep(500000);
                ns = NS_YELLOW;
                break;
            case NS_YELLOW:
                printf("NS: YELLOW\n");
                usleep(500000);
                ns = NS_RED;
                break;
        }

        switch (ew) {
            case EW_GREEN:
                printf("EW: GREEN\n");
                usleep(500000);
                ew = EW_YELLOW;
                break;
            case EW_YELLOW:
                printf("EW: YELLOW\n");
                usleep(500000);
                ew = EW_RED;
                break;
            case EW_RED:
                printf("EW: RED\n");
                usleep(500000);
                ew = EW_GREEN;
                break;
        }
    }

    return 0;
}