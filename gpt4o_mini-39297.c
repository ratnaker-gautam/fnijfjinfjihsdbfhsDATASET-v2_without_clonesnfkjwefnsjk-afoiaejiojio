//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10

typedef struct {
    char name[50];
    int is_on;
    int brightness; // 0 to 100
    char color[20];
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int light_count = 0;

void initialize_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        snprintf(lights[i].name, sizeof(lights[i].name), "Light %d", i + 1);
        lights[i].is_on = 0;
        lights[i].brightness = 0;
        strcpy(lights[i].color, "White");
    }
    light_count = MAX_LIGHTS;
}

void display_lights() {
    printf("\nCurrent Lights Status:\n");
    for (int i = 0; i < light_count; i++) {
        printf("Name: %s, Status: %s, Brightness: %d%%, Color: %s\n", 
                lights[i].name, 
                lights[i].is_on ? "On" : "Off", 
                lights[i].brightness, 
                lights[i].color);
    }
}

void toggle_light(int index) {
    if (index < 0 || index >= light_count) {
        printf("Invalid light selection!\n");
        return;
    }
    
    lights[index].is_on = !lights[index].is_on;
}

void set_brightness(int index, int brightness) {
    if (index < 0 || index >= light_count || brightness < 0 || brightness > 100) {
        printf("Invalid brightness setting!\n");
        return;
    }

    lights[index].brightness = brightness;
}

void set_color(int index, const char* color) {
    if (index < 0 || index >= light_count) {
        printf("Invalid light selection!\n");
        return;
    }
    
    strncpy(lights[index].color, color, sizeof(lights[index].color) - 1);
    lights[index].color[sizeof(lights[index].color) - 1] = '\0'; // Null-terminate
}

int main() {
    initialize_lights();

    int choice;
    int light_index, brightness;
    char color[20];

    do {
        printf("\nSmart Home Light Control\n");
        printf("1. Display Lights\n");
        printf("2. Toggle Light\n");
        printf("3. Set Brightness\n");
        printf("4. Set Color\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            display_lights();
            break;
        case 2:
            printf("Enter light index to toggle (1 to %d): ", light_count);
            scanf("%d", &light_index);
            toggle_light(light_index - 1);
            break;
        case 3:
            printf("Enter light index to set brightness (1 to %d): ", light_count);
            scanf("%d", &light_index);
            printf("Enter brightness (0 to 100): ");
            scanf("%d", &brightness);
            set_brightness(light_index - 1, brightness);
            break;
        case 4:
            printf("Enter light index to set color (1 to %d): ", light_count);
            scanf("%d", &light_index);
            printf("Enter color: ");
            scanf("%s", color);
            set_color(light_index - 1, color);
            break;
        case 5:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice, please try again!\n");
        }
    } while (choice != 5);

    return 0;
}