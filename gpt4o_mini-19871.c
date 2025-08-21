//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int brightness;
    int is_on;
} Light;

void illuminate(Light* light) {
    if (light->is_on) {
        printf("The %s doth shine with a brightness of %d!\n", light->name, light->brightness);
    } else {
        printf("Alas, the %s is not illuminated.\n", light->name);
    }
}

void toggle_light(Light* light) {
    light->is_on = !light->is_on;
    if (light->is_on) {
        printf("The %s hath been lit!\n", light->name);
    } else {
        printf("The %s hath been extinguished!\n", light->name);
    }
}

void set_brightness(Light* light, int brightness) {
    if (brightness < 0 || brightness > 100) {
        printf("The brightness must be between 0 and 100.\n");
    } else {
        light->brightness = brightness;
        printf("The brightness of the %s hath been set to %d.\n", light->name, light->brightness);
    }
}

void display_lights(Light* lights, int count) {
    printf("List of Magical Lights:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - Brightness: %d%%, Status: %s\n", 
               i + 1, 
               lights[i].name, 
               lights[i].brightness, 
               lights[i].is_on ? "On" : "Off");
    }
}

int main() {
    Light lights[MAX_LIGHTS];
    int light_count = 0;
    char command[30];
    char name[NAME_LENGTH];
    int brightness = 0;

    // Initializing magical lights
    strcpy(lights[light_count].name, "Chamber of Secrets");
    lights[light_count].brightness = 50;
    lights[light_count].is_on = 0;
    light_count++;

    strcpy(lights[light_count].name, "Hall of Mirrors");
    lights[light_count].brightness = 75;
    lights[light_count].is_on = 1;
    light_count++;

    strcpy(lights[light_count].name, "Dungeon of Darkness");
    lights[light_count].brightness = 10;
    lights[light_count].is_on = 1;
    light_count++;

    printf("Welcome, Esteemed Lord or Lady! Command thy lights with great care.\n");

    while (1) {
        printf("Enter command (toggle/set/display/exit): ");
        scanf("%s", command);

        if (strcmp(command, "toggle") == 0) {
            printf("Enter the name of the light to toggle: ");
            scanf("%s", name);

            for (int i = 0; i < light_count; i++) {
                if (strcmp(lights[i].name, name) == 0) {
                    toggle_light(&lights[i]);
                    illuminate(&lights[i]);
                    break;
                }
            }

        } else if (strcmp(command, "set") == 0) {
            printf("Enter the name of the light to set brightness: ");
            scanf("%s", name);
            printf("Enter brightness level (0-100): ");
            scanf("%d", &brightness);

            for (int i = 0; i < light_count; i++) {
                if (strcmp(lights[i].name, name) == 0) {
                    set_brightness(&lights[i], brightness);
                    illuminate(&lights[i]);
                    break;
                }
            }

        } else if (strcmp(command, "display") == 0) {
            display_lights(lights, light_count);

        } else if (strcmp(command, "exit") == 0) {
            printf("Farewell, noble soul! May the lights guide thy path.\n");
            break;

        } else {
            printf("A spell of confusion hath been cast. Try again!\n");
        }
    }

    return 0;
}