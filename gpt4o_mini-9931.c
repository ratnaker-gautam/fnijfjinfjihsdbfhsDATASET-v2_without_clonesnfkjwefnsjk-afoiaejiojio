//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10
#define COLOR_LENGTH 20

typedef struct {
    int id;
    int is_on;
    int brightness; // 0 to 100
    char color[COLOR_LENGTH];
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int light_count = 0;

void initialize_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i + 1;
        lights[i].is_on = 0; // all lights are initially off
        lights[i].brightness = 0; // initial brightness is 0
        strcpy(lights[i].color, "White"); // default color is white
    }
}

void show_menu() {
    printf("\nSmart Home Light Control\n");
    printf("1. Turn Light ON/OFF\n");
    printf("2. Change Brightness\n");
    printf("3. Change Color\n");
    printf("4. Show Light Status\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

void turn_light(int id, int state) {
    if (id < 1 || id > light_count) {
        printf("Invalid light ID.\n");
        return;
    }
    lights[id - 1].is_on = state;
    printf("Light %d is now %s.\n", id, state ? "ON" : "OFF");
}

void change_brightness(int id, int brightness) {
    if (id < 1 || id > light_count) {
        printf("Invalid light ID.\n");
        return;
    }
    if (brightness < 0 || brightness > 100) {
        printf("Brightness must be between 0 and 100.\n");
        return;
    }
    lights[id - 1].brightness = brightness;
    printf("Light %d brightness set to %d%%.\n", id, brightness);
}

void change_color(int id, const char *color) {
    if (id < 1 || id > light_count) {
        printf("Invalid light ID.\n");
        return;
    }
    strncpy(lights[id - 1].color, color, COLOR_LENGTH - 1);
    lights[id - 1].color[COLOR_LENGTH - 1] = '\0'; // Ensure null termination
    printf("Light %d color set to %s.\n", id, lights[id - 1].color);
}

void show_light_status() {
    printf("\nLight Status:\n");
    for (int i = 0; i < light_count; i++) {
        printf("Light ID: %d, Status: %s, Brightness: %d%%, Color: %s\n",
               lights[i].id,
               lights[i].is_on ? "ON" : "OFF",
               lights[i].brightness,
               lights[i].color);
    }
}

int main() {
    initialize_lights();
    light_count = MAX_LIGHTS; // Initialize the number of lights

    while (1) {
        show_menu();

        int choice;
        scanf("%d", &choice);

        if (choice == 5) {
            printf("Exiting...\n");
            break;
        }

        int id, brightness;
        char color[COLOR_LENGTH];

        switch (choice) {
            case 1:
                printf("Enter light ID to toggle (1-%d): ", light_count);
                scanf("%d", &id);
                int new_state;
                new_state = lights[id - 1].is_on ? 0 : 1; // Toggle state
                turn_light(id, new_state);
                break;

            case 2:
                printf("Enter light ID to change brightness (1-%d): ", light_count);
                scanf("%d", &id);
                printf("Enter brightness (0-100): ");
                scanf("%d", &brightness);
                change_brightness(id, brightness);
                break;

            case 3:
                printf("Enter light ID to change color (1-%d): ", light_count);
                scanf("%d", &id);
                printf("Enter color: ");
                scanf("%s", color);
                change_color(id, color);
                break;

            case 4:
                show_light_status();
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}