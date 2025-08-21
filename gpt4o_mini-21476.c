//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int is_on;
    int brightness; // from 0 to 100
} Light;

typedef struct {
    Light lights[MAX_LIGHTS];
    int light_count;
} SmartHome;

void initialize_home(SmartHome *home) {
    home->light_count = 0;
}

void add_light(SmartHome *home, const char *name) {
    if (home->light_count < MAX_LIGHTS) {
        strncpy(home->lights[home->light_count].name, name, NAME_LENGTH);
        home->lights[home->light_count].is_on = 0; // Start off
        home->lights[home->light_count].brightness = 0; // Start at 0% brightness
        home->light_count++;
        printf("Added light: %s\n", name);
    } else {
        printf("Maximum number of lights reached.\n");
    }
}

void toggle_light(SmartHome *home, const char *name) {
    for (int i = 0; i < home->light_count; i++) {
        if (strcmp(home->lights[i].name, name) == 0) {
            home->lights[i].is_on = !home->lights[i].is_on;
            printf("Light %s is now %s\n", name, home->lights[i].is_on ? "ON" : "OFF");
            return;
        }
    }
    printf("Light %s not found.\n", name);
}

void set_brightness(SmartHome *home, const char *name, int level) {
    for (int i = 0; i < home->light_count; i++) {
        if (strcmp(home->lights[i].name, name) == 0) {
            if (level >= 0 && level <= 100) {
                home->lights[i].brightness = level;
                printf("Brightness of %s set to %d%%\n", name, level);
            } else {
                printf("Invalid brightness level. Please set between 0 and 100.\n");
            }
            return;
        }
    }
    printf("Light %s not found.\n", name);
}

void reset_home(SmartHome *home) {
    for (int i = 0; i < home->light_count; i++) {
        home->lights[i].is_on = 0;
        home->lights[i].brightness = 0;
    }
    printf("All lights reset to OFF and brightness to 0%%.\n");
}

void show_status(SmartHome *home) {
    printf("\nLight Status:\n");
    for (int i = 0; i < home->light_count; i++) {
        printf("%s: %s, Brightness: %d%%\n", home->lights[i].name, 
            home->lights[i].is_on ? "ON" : "OFF", home->lights[i].brightness);
    }
}

int main() {
    SmartHome my_home;
    initialize_home(&my_home);

    add_light(&my_home, "Living Room");
    add_light(&my_home, "Kitchen");
    add_light(&my_home, "Bedroom");

    int choice;
    char light_name[NAME_LENGTH];
    int brightness_level;

    while (1) {
        printf("\nSmart Home Light Control\n");
        printf("1. Toggle Light\n");
        printf("2. Set Brightness\n");
        printf("3. Reset Lights\n");
        printf("4. Show Status\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter light name to toggle: ");
                scanf("%s", light_name);
                toggle_light(&my_home, light_name);
                break;
            case 2:
                printf("Enter light name to set brightness: ");
                scanf("%s", light_name);
                printf("Enter brightness level (0-100): ");
                scanf("%d", &brightness_level);
                set_brightness(&my_home, light_name, brightness_level);
                break;
            case 3:
                reset_home(&my_home);
                break;
            case 4:
                show_status(&my_home);
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}