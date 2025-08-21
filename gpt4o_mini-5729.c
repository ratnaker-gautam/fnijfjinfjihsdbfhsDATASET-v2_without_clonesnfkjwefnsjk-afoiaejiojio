//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10

typedef struct {
    char name[30];
    int is_on;
    int brightness; // 0 to 100 scale
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int light_count = 0;

void initialize_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        sprintf(lights[i].name, "Light_%d", i + 1);
        lights[i].is_on = 0;
        lights[i].brightness = 0;
    }
}

void add_light(const char *name) {
    if (light_count < MAX_LIGHTS) {
        strncpy(lights[light_count].name, name, sizeof(lights[light_count].name) - 1);
        lights[light_count].is_on = 0;
        lights[light_count].brightness = 0;
        light_count++;
        printf("Added light: %s\n", name);
    } else {
        printf("Cannot add more lights, maximum limit reached.\n");
    }
}

void toggle_light(int index) {
    lights[index].is_on = !lights[index].is_on;
    printf("%s is now %s.\n", lights[index].name, lights[index].is_on ? "ON" : "OFF");
}

void set_brightness(int index, int brightness) {
    if (brightness < 0 || brightness > 100) {
        printf("Invalid brightness value. It must be between 0 and 100.\n");
        return;
    }
    lights[index].brightness = brightness;
    printf("Brightness of %s set to %d%%.\n", lights[index].name, brightness);
}

void show_status() {
    printf("\n--- Lights Status ---\n");
    for (int i = 0; i < light_count; i++) {
        printf("%s: %s | Brightness: %d%%\n", lights[i].name, lights[i].is_on ? "ON" : "OFF", lights[i].brightness);
    }
    printf("---------------------\n\n");
}

int find_light(const char *name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    int choice, index, brightness;
    char name[30];

    initialize_lights();
    
    while (1) {
        printf("Smart Home Light Control\n");
        printf("1. Add Light\n");
        printf("2. Toggle Light\n");
        printf("3. Set Brightness\n");
        printf("4. Show Status\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter light name: ");
                scanf("%s", name);
                add_light(name);
                break;
            case 2:
                printf("Enter light name to toggle: ");
                scanf("%s", name);
                index = find_light(name);
                if (index != -1) {
                    toggle_light(index);
                } else {
                    printf("Light not found!\n");
                }
                break;
            case 3:
                printf("Enter light name to set brightness: ");
                scanf("%s", name);
                index = find_light(name);
                if (index != -1) {
                    printf("Enter brightness (0-100): ");
                    scanf("%d", &brightness);
                    set_brightness(index, brightness);
                } else {
                    printf("Light not found!\n");
                }
                break;
            case 4:
                show_status();
                break;
            case 5:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
                break;
        }
    }

    return 0;
}