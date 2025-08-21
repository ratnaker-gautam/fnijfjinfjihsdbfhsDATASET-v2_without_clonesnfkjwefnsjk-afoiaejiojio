//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LIGHTS 10
#define LIGHT_ON 1
#define LIGHT_OFF 0

typedef struct {
    char name[30];
    int state;
} Light;

Light lights[MAX_LIGHTS];
int light_count = 0;

void init_lights() {
    for(int i = 0; i < MAX_LIGHTS; i++) {
        snprintf(lights[i].name, sizeof(lights[i].name), "Light %d", i + 1);
        lights[i].state = LIGHT_OFF;
    }
    light_count = MAX_LIGHTS;
}

void toggle_light(int index) {
    if(index < 0 || index >= light_count) {
        printf("Invalid light index!\n");
        return;
    }
    lights[index].state = !lights[index].state;
    printf("%s is now %s.\n", lights[index].name, lights[index].state == LIGHT_ON ? "ON" : "OFF");
}

void display_lights() {
    printf("\nLight Status:\n");
    for(int i = 0; i < light_count; i++) {
        printf("[%d] %s: %s\n", i, lights[i].name, lights[i].state == LIGHT_ON ? "ON" : "OFF");
    }
}

void control_lights() {
    int choice = -1;
    while(choice != 0) {
        printf("\nSmart Light Control:\n");
        printf("1. Toggle Light\n");
        printf("2. Show Light Status\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        if(choice == 1) {
            int index;
            printf("Enter light index to toggle (0-%d): ", light_count - 1);
            scanf("%d", &index);
            toggle_light(index);
        }
        else if(choice == 2) {
            display_lights();
        }
        else if(choice != 0) {
            printf("Invalid option. Please try again.\n");
        }
    }
}

void save_state() {
    FILE *file = fopen("lights_state.txt", "w");
    if(file) {
        for(int i = 0; i < light_count; i++) {
            fprintf(file, "%s:%d\n", lights[i].name, lights[i].state);
        }
        fclose(file);
        printf("Light state saved!\n");
    } else {
        printf("Error saving the state!\n");
    }
}

void load_state() {
    FILE *file = fopen("lights_state.txt", "r");
    if(file) {
        char buffer[50];
        while(fgets(buffer, sizeof(buffer), file)) {
            char name[30];
            int state;
            sscanf(buffer, "%[^:]:%d", name, &state);
            for(int i = 0; i < light_count; i++) {
                if(strcmp(lights[i].name, name) == 0) {
                    lights[i].state = state;
                }
            }
        }
        fclose(file);
        printf("Light state loaded!\n");
    } else {
        printf("No saved state found!\n");
    }
}

int main() {
    init_lights();
    load_state();
    control_lights();
    save_state();
    return 0;
}