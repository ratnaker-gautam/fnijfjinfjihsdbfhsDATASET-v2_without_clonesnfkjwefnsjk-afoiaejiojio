//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10
#define MAX_COLOR_LENGTH 20

typedef struct {
    int id;
    int is_on;
    int brightness; // 0 to 100
    char color[MAX_COLOR_LENGTH];
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int light_count = 0;

void initialize_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i + 1;
        lights[i].is_on = 0;
        lights[i].brightness = 0;
        strcpy(lights[i].color, "White");
    }
    light_count = MAX_LIGHTS;
}

void display_lights() {
    for (int i = 0; i < light_count; i++) {
        printf("Light %d - Status: %s, Brightness: %d%%, Color: %s\n",
               lights[i].id,
               lights[i].is_on ? "On" : "Off",
               lights[i].brightness,
               lights[i].color);
    }
}

void turn_on_light(int id) {
    if (id < 1 || id > light_count) {
        printf("Invalid light ID.\n");
        return;
    }
    lights[id - 1].is_on = 1;
    printf("Light %d is turned ON.\n", id);
}

void turn_off_light(int id) {
    if (id < 1 || id > light_count) {
        printf("Invalid light ID.\n");
        return;
    }
    lights[id - 1].is_on = 0;
    printf("Light %d is turned OFF.\n", id);
}

void set_brightness(int id, int brightness) {
    if (id < 1 || id > light_count) {
        printf("Invalid light ID.\n");
        return;
    }
    if (brightness < 0 || brightness > 100) {
        printf("Brightness must be between 0 and 100.\n");
        return;
    }
    lights[id - 1].brightness = brightness;
    printf("Brightness of Light %d is set to %d%%.\n", id, brightness);
}

void change_color(int id, const char* color) {
    if (id < 1 || id > light_count) {
        printf("Invalid light ID.\n");
        return;
    }
    strncpy(lights[id - 1].color, color, MAX_COLOR_LENGTH - 1);
    lights[id - 1].color[MAX_COLOR_LENGTH - 1] = '\0'; // Ensure null-termination
    printf("Color of Light %d is changed to %s.\n", id, color);
}

int main() {
    initialize_lights();
    int choice, id, brightness;
    char color[MAX_COLOR_LENGTH];

    while (1) {
        printf("\nSmart Home Light Control\n");
        printf("1. Display Lights\n");
        printf("2. Turn ON Light\n");
        printf("3. Turn OFF Light\n");
        printf("4. Set Brightness\n");
        printf("5. Change Color\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_lights();
                break;
            case 2:
                printf("Enter Light ID to turn ON: ");
                scanf("%d", &id);
                turn_on_light(id);
                break;
            case 3:
                printf("Enter Light ID to turn OFF: ");
                scanf("%d", &id);
                turn_off_light(id);
                break;
            case 4:
                printf("Enter Light ID to set brightness: ");
                scanf("%d", &id);
                printf("Enter Brightness (0-100): ");
                scanf("%d", &brightness);
                set_brightness(id, brightness);
                break;
            case 5:
                printf("Enter Light ID to change color: ");
                scanf("%d", &id);
                printf("Enter Color: ");
                scanf("%s", color);
                change_color(id, color);
                break;
            case 6:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}