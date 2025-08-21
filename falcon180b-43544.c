//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 24
#define TEMP_MIN 20
#define TEMP_MAX 40
#define HUM_MIN 0
#define HUM_MAX 100
#define WIND_MIN 0
#define WIND_MAX 20
#define PRESS_MIN 900
#define PRESS_MAX 1100
#define RAIN_MIN 0
#define RAIN_MAX 5
#define CLOUD_MIN 0
#define CLOUD_MAX 5

typedef struct {
    char icon;
    int temp;
    int hum;
    int wind;
    int press;
    int rain;
    int cloud;
} weather;

void draw_weather(weather w) {
    printf("\n");
    printf(" %c %dC ", w.icon, w.temp);
    printf("Humidity: %d%%\n", w.hum);
    printf("Wind: %d km/h\n", w.wind);
    printf("Pressure: %d hPa\n", w.press);
    printf("Rainfall: %d mm\n", w.rain);
    printf("Cloud cover: %d%%\n", w.cloud);
}

weather generate_weather(int temp, int hum, int wind, int press, int rain, int cloud) {
    weather w;
    w.icon = (char)rand() % 7 + 65;
    w.temp = temp;
    w.hum = hum;
    w.wind = wind;
    w.press = press;
    w.rain = rain;
    w.cloud = cloud;
    return w;
}

int main() {
    srand(time(NULL));
    int temp = rand() % (TEMP_MAX - TEMP_MIN) + TEMP_MIN;
    int hum = rand() % (HUM_MAX - HUM_MIN) + HUM_MIN;
    int wind = rand() % (WIND_MAX - WIND_MIN) + WIND_MIN;
    int press = rand() % (PRESS_MAX - PRESS_MIN) + PRESS_MIN;
    int rain = rand() % (RAIN_MAX - RAIN_MIN) + RAIN_MIN;
    int cloud = rand() % (CLOUD_MAX - CLOUD_MIN) + CLOUD_MIN;
    weather w = generate_weather(temp, hum, wind, press, rain, cloud);
    draw_weather(w);
    return 0;
}