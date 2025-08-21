//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_LIGHTS 5
#define MAX_BRIGHTNESS 100
#define MIN_BRIGHTNESS 0
#define FADE_DURATION 1.0

// Struct to hold light properties
typedef struct {
    int id;
    int brightness;
    time_t last_updated;
} Light;

Light lights[NUM_LIGHTS];

void init_lights() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i].id = i + 1;
        lights[i].brightness = rand() % (MAX_BRIGHTNESS - MIN_BRIGHTNESS + 1) + MIN_BRIGHTNESS;
        lights[i].last_updated = time(NULL);
    }
}

void update_lights() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        time_t now = time(NULL);
        if (difftime(now, lights[i].last_updated) > FADE_DURATION) {
            lights[i].brightness = rand() % (MAX_BRIGHTNESS - MIN_BRIGHTNESS + 1) + MIN_BRIGHTNESS;
            lights[i].last_updated = now;
        }
    }
}

void fade_light(int id, int target_brightness, float duration) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (lights[i].id == id) {
            float start_brightness = lights[i].brightness;
            float end_brightness = target_brightness;
            float delta_brightness = end_brightness - start_brightness;
            float elapsed_time = 0.0;

            while (elapsed_time < duration) {
                update_lights();
                elapsed_time += FADE_DURATION;
            }

            lights[i].brightness = end_brightness;
        }
    }
}

int main() {
    init_lights();

    int target_light_id = 1;
    int target_brightness = 50;
    float fade_duration = 2.0;

    fade_light(target_light_id, target_brightness, fade_duration);

    for (int i = 0; i < NUM_LIGHTS; i++) {
        printf("Light %d: Brightness %d\n", lights[i].id, lights[i].brightness);
    }

    return 0;
}