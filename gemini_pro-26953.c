//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: irregular
// ~~ A Light Symphony ~~

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// ~~ The Smart Home ~~
typedef struct {
    bool on;
    int brightness;
    char name[20];
} Light;

// ~~ The Smart Home Controller ~~
typedef struct {
    Light lights[10];
    int num_lights;
} SmartHome;

// ~~ The Light Show ~~
void light_show(SmartHome* home) {
    for (int i = 0; i < home->num_lights; i++) {
        if (home->lights[i].on) {
            printf("Light %s: Brightness %d\n", home->lights[i].name, home->lights[i].brightness);
        }
    }
}

// ~~ Set the Scene ~~
void set_scene(SmartHome* home, char* scene_name) {
    if (strcmp(scene_name, "day") == 0) {
        for (int i = 0; i < home->num_lights; i++) {
            home->lights[i].on = true;
            home->lights[i].brightness = 100;
        }
    } else if (strcmp(scene_name, "night") == 0) {
        for (int i = 0; i < home->num_lights; i++) {
            home->lights[i].on = false;
        }
    } else {
        printf("Invalid scene: %s\n", scene_name);
    }
}

// ~~ Main ~~
int main() {
    // ~~ Create the Smart Home ~~
    SmartHome home;
    home.num_lights = 5;

    // ~~ Initialize the Lights ~~
    strcpy(home.lights[0].name, "Living Room");
    home.lights[0].on = false;
    home.lights[0].brightness = 50;

    strcpy(home.lights[1].name, "Kitchen");
    home.lights[1].on = true;
    home.lights[1].brightness = 75;

    strcpy(home.lights[2].name, "Bathroom");
    home.lights[2].on = false;
    home.lights[2].brightness = 25;

    strcpy(home.lights[3].name, "Bedroom");
    home.lights[3].on = true;
    home.lights[3].brightness = 100;

    strcpy(home.lights[4].name, "Hallway");
    home.lights[4].on = true;
    home.lights[4].brightness = 50;

    // ~~ Run the Light Show ~~
    light_show(&home);

    // ~~ Set the Scene ~~
    set_scene(&home, "night");

    // ~~ Run the Light Show Again ~~
    light_show(&home);

    return 0;
}