//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100

int main() {
    srand(time(NULL));

    int weather[N];
    for (int i = 0; i < N; i++) {
        weather[i] = rand() % 4;
    }

    int days = 0;
    while (days < N) {
        int rain = 0;
        int sun = 0;
        int clouds = 0;
        int snow = 0;
        for (int i = 0; i < N; i++) {
            switch (weather[i]) {
            case 0:
                rain++;
                break;
            case 1:
                sun++;
                break;
            case 2:
                clouds++;
                break;
            case 3:
                snow++;
                break;
            }
        }

        printf("Day %d: rain=%d, sun=%d, clouds=%d, snow=%d\n", days + 1, rain, sun, clouds, snow);

        for (int i = 0; i < N; i++) {
            int r = rand() % 100;
            if (r < 20) {
                weather[i] = (weather[i] + 1) % 4;
            }
        }

        days++;
    }

    return 0;
}