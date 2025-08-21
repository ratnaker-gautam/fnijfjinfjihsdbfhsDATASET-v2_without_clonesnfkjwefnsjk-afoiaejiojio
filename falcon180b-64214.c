//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LIGHTS 10
#define LIGHT_ON 1
#define LIGHT_OFF 0

// Light structure
typedef struct {
    char name[20];
    int status;
    time_t last_changed;
} Light;

// Function prototypes
void init_lights(Light lights[]);
void set_light_status(Light lights[], char* name, int status);
void print_light_status(Light lights[]);
void update_light_status(Light lights[]);

int main() {
    Light lights[MAX_LIGHTS];
    init_lights(lights);

    while (1) {
        int choice;
        printf("\nSmart Home Light Control\n");
        printf("1. Turn light on/off\n");
        printf("2. Print light status\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char name[20];
                printf("Enter light name: ");
                scanf("%s", name);
                printf("Enter status (1 for on, 0 for off): ");
                scanf("%d", &lights[0].status);
                set_light_status(lights, name, lights[0].status);
                printf("Light status updated.\n");
                break;
            case 2:
                print_light_status(lights);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}

// Initializes all lights to off status
void init_lights(Light lights[]) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].status = LIGHT_OFF;
        strcpy(lights[i].name, "");
        lights[i].last_changed = 0;
    }
}

// Sets the status of a light with the given name
void set_light_status(Light lights[], char* name, int status) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].status = status;
            lights[i].last_changed = time(NULL);
            return;
        }
    }
}

// Prints the status of all lights
void print_light_status(Light lights[]) {
    printf("\nLight Status:\n");
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].status == LIGHT_ON) {
            printf("%s is on\n", lights[i].name);
        } else {
            printf("%s is off\n", lights[i].name);
        }
    }
}

// Updates the status of lights that have been on for too long
void update_light_status(Light lights[]) {
    time_t current_time = time(NULL);
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].status == LIGHT_ON && current_time - lights[i].last_changed > 3600) {
            lights[i].status = LIGHT_OFF;
            printf("%s turned off automatically.\n", lights[i].name);
        }
    }
}