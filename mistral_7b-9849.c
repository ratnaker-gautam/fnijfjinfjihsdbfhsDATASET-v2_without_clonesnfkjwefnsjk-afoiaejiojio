//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PI M_PI
#define SQR(x) (x) * (x)

struct Weather {
    double temp_c;
    double temp_f;
    int rain;
    int snow;
    int wind;
    double pressure;
};

void init_weather(struct Weather* w) {
    w->temp_c = 0.0;
    w->temp_f = 32.0;
    w->rain = 0;
    w->snow = 0;
    w->wind = 0;
    w->pressure = 1013.0;
}

void update_weather(struct Weather* w) {
    double rand_num;

    rand_num = (double)rand() / RAND_MAX;

    if (rand_num < 0.1) {
        w->rain = 1;
        w->pressure -= 1.0;
    } else if (rand_num < 0.2) {
        w->snow = 1;
        w->pressure -= 3.0;
    }

    w->temp_c += (double)rand() / RAND_MAX * 5.0 - 2.5;
    w->temp_f = w->temp_c * 1.8 + 32.0;

    w->wind = (int)(10.0 * rand() / RAND_MAX);
}

int main() {
    srand(time(NULL));

    struct Weather weather;

    init_weather(&weather);

    int i;

    for (i = 0; i < 10; i++) {
        update_weather(&weather);
        printf("\nTEMP_C : %lf\nTEMP_F : %lf\nRAIN : %d\nSNOW : %d\nWIND : %d\nPRESSURE : %lf", weather.temp_c, weather.temp_f, weather.rain, weather.snow, weather.wind, weather.pressure);
    }

    return 0;
}