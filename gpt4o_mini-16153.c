//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LIGHTS 10
#define LIGHT_ON "on"
#define LIGHT_OFF "off"

typedef struct {
    char name[50];
    int id;
    char state[4]; // "on" or "off"
} Light;

Light lights[MAX_LIGHTS];
int light_count = 0;

void initialize_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        snprintf(lights[i].name, sizeof(lights[i].name), "Light %d", i + 1);
        lights[i].id = i + 1;
        strcpy(lights[i].state, LIGHT_OFF);
    }
    light_count = MAX_LIGHTS;
}

void print_light_status() {
    printf("\nCurrent Light Status:\n");
    for (int i = 0; i < light_count; i++) {
        printf("%s (ID: %d) is %s\n", lights[i].name, lights[i].id, lights[i].state);
    }
    printf("\n");
}

void turn_on_light(int id) {
    if (id > 0 && id <= light_count) {
        strcpy(lights[id - 1].state, LIGHT_ON);
        printf("%s turned on.\n", lights[id - 1].name);
    } else {
        printf("Invalid Light ID: %d\n", id);
    }
}

void turn_off_light(int id) {
    if (id > 0 && id <= light_count) {
        strcpy(lights[id - 1].state, LIGHT_OFF);
        printf("%s turned off.\n", lights[id - 1].name);
    } else {
        printf("Invalid Light ID: %d\n", id);
    }
}

void toggle_light(int id) {
    if (id > 0 && id <= light_count) {
        if (strcmp(lights[id - 1].state, LIGHT_ON) == 0) {
            turn_off_light(id);
        } else {
            turn_on_light(id);
        }
    } else {
        printf("Invalid Light ID: %d\n", id);
    }
}

void show_options() {
    printf("Options:\n");
    printf("1. Turn on a light\n");
    printf("2. Turn off a light\n");
    printf("3. Toggle a light\n");
    printf("4. Show all lights status\n");
    printf("5. Exit\n");
}

int main() {
    int choice, light_id;

    initialize_lights();

    while (1) {
        show_options();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter light ID to turn on: ");
                scanf("%d", &light_id);
                turn_on_light(light_id);
                break;
            case 2:
                printf("Enter light ID to turn off: ");
                scanf("%d", &light_id);
                turn_off_light(light_id);
                break;
            case 3:
                printf("Enter light ID to toggle: ");
                scanf("%d", &light_id);
                toggle_light(light_id);
                break;
            case 4:
                print_light_status();
                break;
            case 5:
                printf("Exiting the Smart Home Light Control System. Goodbye!\n");
                return 0;
            default:
                printf("Invalid option. Please try again.\n");
        }
        
        printf("\n");
        sleep(1); // Delay for a smoother user experience
    }

    return 0;
}