//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LIGHTS 10
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    int brightness; // 0: off, 1-100: brightness level
    int state; // 0: off, 1: on
} Light;

Light lights[MAX_LIGHTS];
int light_count = 0;

// Function prototypes
void add_light(char *name);
void set_brightness(int index, int brightness);
void toggle_light(int index);
void display_lights();
void control_lights();

int main() {
    printf("Welcome to the Dusk-Control System.\n");
    printf("In this post-apocalyptic world, you manage your dwindling energy resources\n");
    printf("by controlling the lights of your crumbled haven.\n");
    
    add_light("Living Room");
    add_light("Kitchen");
    add_light("Bathroom");
    
    char command[50];

    while (1) {
        printf("\nEnter command (control, display, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline
        
        if (strcmp(command, "control") == 0) {
            control_lights();
        } else if (strcmp(command, "display") == 0) {
            display_lights();
        } else if (strcmp(command, "exit") == 0) {
            printf("Shutting down Dusk-Control System. Stay vigilant!\n");
            break;
        } else {
            printf("Unknown command. Free your mind from the chaos.\n");
        }
    }
    
    return 0;
}

void add_light(char *name) {
    if (light_count < MAX_LIGHTS) {
        strncpy(lights[light_count].name, name, NAME_LENGTH);
        lights[light_count].brightness = 0;
        lights[light_count].state = 0;
        light_count++;
        printf("Added light: %s\n", name);
    } else {
        printf("Light system full. Cannot add more lights.\n");
    }
}

void set_brightness(int index, int brightness) {
    if (index >= 0 && index < light_count) {
        if (brightness < 0 || brightness > 100) {
            printf("Invalid brightness. Must be between 0 and 100.\n");
            return;
        }
        lights[index].brightness = brightness;
        lights[index].state = brightness > 0 ? 1 : 0;
        printf("Set brightness of '%s' to %d\n", lights[index].name, brightness);
    } else {
        printf("Light index out of range.\n");
    }
}

void toggle_light(int index) {
    if (index >= 0 && index < light_count) {
        lights[index].state = !lights[index].state;
        lights[index].brightness = lights[index].state ? 50 : 0; // Default brightness when turned on
        printf("Toggled light '%s' to %s\n", lights[index].name, lights[index].state ? "ON" : "OFF");
    } else {
        printf("Light index out of range.\n");
    }
}

void display_lights() {
    printf("--- Current Lights Status ---\n");
    for (int i = 0; i < light_count; i++) {
        printf("Light %d: %s | State: %s | Brightness: %d\n", i + 1, lights[i].name,
               lights[i].state ? "ON" : "OFF", lights[i].brightness);
    }
}

void control_lights() {
    int choice, brightness;
    display_lights();
    
    printf("Select light to control (1 to %d): ", light_count);
    scanf("%d", &choice);
    choice--; // Convert to zero-based index

    if (choice < 0 || choice >= light_count) {
        printf("Invalid choice. Seek shelter!\n");
        return;
    }

    printf("1. Toggle\n2. Set Brightness\nChoose action: ");
    scanf("%d", &choice);

    if (choice == 1) {
        toggle_light(choice);
    } else if (choice == 2) {
        printf("Enter brightness (0-100): ");
        scanf("%d", &brightness);
        set_brightness(choice, brightness);
    } else {
        printf("Invalid action. The wasteland can be confusing.\n");
    }

    // Clean buffer
    while (getchar() != '\n');
}