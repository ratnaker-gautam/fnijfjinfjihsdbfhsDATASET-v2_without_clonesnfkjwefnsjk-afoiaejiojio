//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10
#define COLOR_LENGTH 20

typedef struct {
    int id;
    int is_on;
    int brightness; // Range from 0 to 100
    char color[COLOR_LENGTH];
} Light;

Light lights[MAX_LIGHTS];
int light_count = 0;

void initialize_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i + 1;
        lights[i].is_on = 0; // All lights are initially off
        lights[i].brightness = 0;
        strcpy(lights[i].color, "white");
    }
    light_count = MAX_LIGHTS;
}

void display_lights() {
    printf("Current Light States:\n");
    for (int i = 0; i < light_count; i++) {
        printf("Light %d: %s, Brightness: %d%%, Color: %s\n", 
               lights[i].id, 
               lights[i].is_on ? "On" : "Off", 
               lights[i].brightness, 
               lights[i].color);
    }
}

void turn_light_on(int id) {
    if (id > 0 && id <= light_count) {
        lights[id - 1].is_on = 1;
        printf("Light %d is now ON.\n", id);
    } else {
        printf("Invalid light ID!\n");
    }
}

void turn_light_off(int id) {
    if (id > 0 && id <= light_count) {
        lights[id - 1].is_on = 0;
        printf("Light %d is now OFF.\n", id);
    } else {
        printf("Invalid light ID!\n");
    }
}

void set_brightness(int id, int brightness) {
    if (id > 0 && id <= light_count) {
        if (brightness >= 0 && brightness <= 100) {
            lights[id - 1].brightness = brightness;
            printf("Light %d brightness set to %d%%.\n", id, brightness);
        } else {
            printf("Brightness must be between 0 and 100!\n");
        }
    } else {
        printf("Invalid light ID!\n");
    }
}

void change_color(int id, const char *color) {
    if (id > 0 && id <= light_count) {
        strncpy(lights[id - 1].color, color, COLOR_LENGTH - 1);
        lights[id - 1].color[COLOR_LENGTH - 1] = '\0'; // Null-terminate
        printf("Light %d color changed to %s.\n", id, color);
    } else {
        printf("Invalid light ID!\n");
    }
}

void show_menu() {
    printf("\nSmart Home Light Control\n");
    printf("1. Display Light States\n");
    printf("2. Turn Light On\n");
    printf("3. Turn Light Off\n");
    printf("4. Set Brightness\n");
    printf("5. Change Color\n");
    printf("0. Exit\n");
}

int main() {
    int choice, id, brightness;
    char color[COLOR_LENGTH];

    initialize_lights();

    do {
        show_menu();
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_lights();
                break;
            case 2:
                printf("Enter the Light ID to turn ON: ");
                scanf("%d", &id);
                turn_light_on(id);
                break;
            case 3:
                printf("Enter the Light ID to turn OFF: ");
                scanf("%d", &id);
                turn_light_off(id);
                break;
            case 4:
                printf("Enter the Light ID to set brightness: ");
                scanf("%d", &id);
                printf("Enter brightness (0-100): ");
                scanf("%d", &brightness);
                set_brightness(id, brightness);
                break;
            case 5:
                printf("Enter the Light ID to change color: ");
                scanf("%d", &id);
                printf("Enter new color: ");
                scanf("%s", color);
                change_color(id, color);
                break;
            case 0:
                printf("Exiting Smart Home Light Control.\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}