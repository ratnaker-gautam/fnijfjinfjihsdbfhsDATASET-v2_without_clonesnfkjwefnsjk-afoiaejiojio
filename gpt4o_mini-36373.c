//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LIGHTS 10

typedef enum {
    OFF,
    ON
} light_status;

typedef struct {
    char name[20];
    light_status status;
    int brightness; // 0 to 100
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int light_count = 0;

void add_light(const char *name) {
    if (light_count >= MAX_LIGHTS) {
        printf("Maximum light limit reached!\n");
        return;
    }
    strcpy(lights[light_count].name, name);
    lights[light_count].status = OFF;
    lights[light_count].brightness = 0;
    light_count++;
    printf("Added light: %s\n", name);
}

void toggle_light(const char *name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].status = (lights[i].status == OFF) ? ON : OFF;
            printf("Toggled light: %s to %s\n", name, (lights[i].status == ON) ? "ON" : "OFF");
            return;
        }
    }
    printf("Light %s not found!\n", name);
}

void set_brightness(const char *name, int brightness) {
    if (brightness < 0 || brightness > 100) {
        printf("Brightness must be between 0 and 100!\n");
        return;
    }
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].brightness = brightness;
            printf("Set brightness of %s to %d%%\n", name, brightness);
            return;
        }
    }
    printf("Light %s not found!\n", name);
}

void list_lights() {
    printf("Listing lights:\n");
    for (int i = 0; i < light_count; i++) {
        printf("Light: %s, Status: %s, Brightness: %d%%\n", 
                lights[i].name, 
                (lights[i].status == ON) ? "ON" : "OFF", 
                lights[i].brightness);
    }
}

void simulate_time_passage(int hours) {
    printf("Simulating time passage of %d hours...\n", hours);
    for (int hour = 0; hour < hours; hour++) {
        for (int i = 0; i < light_count; i++) {
            if (lights[i].status == ON) {
                printf("Light %s is shining brightly!\n", lights[i].name);
            } else {
                printf("Light %s is OFF... shh...\n", lights[i].name);
            }
        }
        sleep(1); // Simulate time passage of one hour
    }
}

void main_menu() {
    printf("\n------ Welcome to Smart Light Control! ------\n");
    printf("Commands:\n");
    printf("1. Add Light\n");
    printf("2. Toggle Light\n");
    printf("3. Set Brightness\n");
    printf("4. List Lights\n");
    printf("5. Simulate Time Passage\n");
    printf("6. Exit\n");
}

int main() {
    char command[50];
    int brightness, hours;
    char name[20];

    add_light("Living Room");
    add_light("Kitchen");
    add_light("Bedroom");
    
    while (1) {
        main_menu();
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        
        if (strcmp(command, "1\n") == 0) {
            printf("Enter light name: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = '\0';  // Remove newline
            add_light(name);
        } else if (strcmp(command, "2\n") == 0) {
            printf("Enter light name to toggle: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = '\0';
            toggle_light(name);
        } else if (strcmp(command, "3\n") == 0) {
            printf("Enter light name: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = '\0';
            printf("Enter brightness (0-100): ");
            scanf("%d", &brightness);
            getchar(); // Clear newline in buffer
            set_brightness(name, brightness);
        } else if (strcmp(command, "4\n") == 0) {
            list_lights();
        } else if (strcmp(command, "5\n") == 0) {
            printf("Enter number of hours to simulate: ");
            scanf("%d", &hours);
            getchar(); // Clear newline in buffer
            simulate_time_passage(hours);
        } else if (strcmp(command, "6\n") == 0) {
            printf("Exiting Smart Light Control. Have a bright day!\n");
            break;
        } else {
            printf("Unknown command! Please try again.\n");
        }
    }

    return 0;
}