//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LIGHTS 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int is_on;
} Light;

Light lights[MAX_LIGHTS];
int total_lights = 0;

void init_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        snprintf(lights[i].name, MAX_NAME_LENGTH, "Light %d", i + 1);
        lights[i].is_on = 0;
    }
}

void add_light(char *light_name) {
    if (total_lights < MAX_LIGHTS) {
        snprintf(lights[total_lights].name, MAX_NAME_LENGTH, "%s", light_name);
        lights[total_lights].is_on = 0;
        total_lights++;
        printf("Added %s\n", light_name);
    } else {
        printf("Maximum lights reached!\n");
    }
}

void toggle_light(int light_index) {
    if (light_index >= 0 && light_index < total_lights) {
        lights[light_index].is_on = !lights[light_index].is_on;
        printf("%s is now %s\n", lights[light_index].name, lights[light_index].is_on ? "ON" : "OFF");
    } else {
        printf("Light index out of range!\n");
    }
}

void list_lights() {
    printf("Available Lights:\n");
    for (int i = 0; i < total_lights; i++) {
        printf("%d. %s - %s\n", i + 1, lights[i].name, lights[i].is_on ? "ON" : "OFF");
    }
}

void user_input() {
    char command[50];
    while (1) {
        printf("\nEnter command (add, toggle, list, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "add") == 0) {
            char light_name[MAX_NAME_LENGTH];
            printf("Enter light name: ");
            fgets(light_name, sizeof(light_name), stdin);
            light_name[strcspn(light_name, "\n")] = 0; // Remove trailing newline
            add_light(light_name);
        } else if (strcmp(command, "toggle") == 0) {
            int light_num;
            printf("Enter light number to toggle: ");
            scanf("%d", &light_num);
            getchar();  // Clear trailing newline
            toggle_light(light_num - 1);
        } else if (strcmp(command, "list") == 0) {
            list_lights();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting program. Goodbye!\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }
}

int main() {
    init_lights();
    user_input();
    return 0;
}