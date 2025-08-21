//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LOVE 1
#define HATE 0

typedef struct {
    int love_status;
    float temperature;
    float humidity;
} RomeoJuliet;

void update_weather(RomeoJuliet *rj) {
    rj->temperature += (rand() % 5) - 2;
    rj->humidity += (rand() % 3) - 1;
}

void print_status(const RomeoJuliet *rj) {
    printf("Romeo's love status: %s\n", rj->love_status == LOVE ? "LOVES" : "HATES");
    printf("Current weather: Temperature %.2f°C, Humidity %.2f%%\n", rj->temperature, rj->humidity);
}

int main() {
    srand(time(NULL));
    RomeoJuliet romeo, juliet;
    int day = 1;

    romeo.love_status = LOVE;
    juliet.love_status = LOVE;

    while (day <= 14) {
        update_weather(&romeo);
        update_weather(&juliet);

        if (romeo.temperature < 15 || romeo.temperature > 25) {
            romeo.love_status = HATE;
            printf("Day %d: Romeo's love turns to hate due to extreme temperature (%d°C).\n", day, (int)romeo.temperature);
        }

        if (juliet.humidity > 70 || juliet.humidity < 30) {
            juliet.love_status = HATE;
            printf("Day %d: Juliet's love turns to hate due to extreme humidity (%d%%).\n", day, (int)juliet.humidity);
        }

        print_status(&romeo);
        print_status(&juliet);

        if (romeo.love_status == HATE && juliet.love_status == HATE) {
            printf("Day %d: Romeo and Juliet's love story ends in tragedy.\n", day);
            break;
        }

        day++;
        sleep(1);
    }

    return 0;
}