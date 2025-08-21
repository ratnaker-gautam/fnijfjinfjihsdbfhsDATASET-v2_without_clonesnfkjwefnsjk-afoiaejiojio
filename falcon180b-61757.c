//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LIGHTS 5
#define MIN_BRIGHTNESS 1
#define MAX_BRIGHTNESS 100
#define MIN_DURATION 1
#define MAX_DURATION 60

typedef struct {
    int brightness;
    time_t duration;
} Light;

Light lights[NUM_LIGHTS];

void set_light(int index, int brightness, time_t duration) {
    lights[index].brightness = brightness;
    lights[index].duration = duration;
}

void turn_on_light(int index) {
    lights[index].brightness = MIN_BRIGHTNESS;
    lights[index].duration = MAX_DURATION;
}

void turn_off_light(int index) {
    lights[index].brightness = 0;
    lights[index].duration = 0;
}

void update_lights() {
    time_t current_time = time(NULL);
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (lights[i].brightness > 0) {
            if (lights[i].duration > 0) {
                if (difftime(current_time, lights[i].duration) > 0) {
                    lights[i].brightness -= 1;
                } else {
                    turn_off_light(i);
                }
            } else {
                turn_off_light(i);
            }
        } else if (lights[i].duration > 0) {
            if (difftime(current_time, lights[i].duration) > 0) {
                lights[i].brightness += 1;
            } else {
                turn_off_light(i);
            }
        }
    }
}

void print_lights() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        printf("Light %d: %d (%.2f%%)\n", i + 1, lights[i].brightness, (float)lights[i].brightness / MAX_BRIGHTNESS * 100);
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < NUM_LIGHTS; i++) {
        set_light(i, rand() % (MAX_BRIGHTNESS - MIN_BRIGHTNESS + 1) + MIN_BRIGHTNESS, rand() % (MAX_DURATION - MIN_DURATION + 1) + MIN_DURATION);
    }
    while (1) {
        update_lights();
        print_lights();
        sleep(1);
    }
    return 0;
}