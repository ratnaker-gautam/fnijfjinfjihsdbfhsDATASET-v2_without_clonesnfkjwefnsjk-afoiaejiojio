//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10

typedef struct {
    char name[30];
    int isOn;
    char color[30];
    int brightness; // range from 0 to 100
} Light;

typedef struct {
    Light lights[MAX_LIGHTS];
    int count;
} SmartHome;

void initialize(SmartHome *home) {
    home->count = 0;
}

void addLight(SmartHome *home, const char *name) {
    if (home->count < MAX_LIGHTS) {
        Light newLight;
        strcpy(newLight.name, name);
        newLight.isOn = 0;
        strcpy(newLight.color, "White");
        newLight.brightness = 100;
        home->lights[home->count++] = newLight;
    } else {
        printf("Cannot add more lights. Maximum limit reached!\n");
    }
}

void toggleLight(SmartHome *home, const char *name) {
    for (int i = 0; i < home->count; i++) {
        if (strcmp(home->lights[i].name, name) == 0) {
            home->lights[i].isOn = !home->lights[i].isOn;
            printf("Light '%s' is now %s.\n", name, home->lights[i].isOn ? "ON" : "OFF");
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void setColor(SmartHome *home, const char *name, const char *color) {
    for (int i = 0; i < home->count; i++) {
        if (strcmp(home->lights[i].name, name) == 0) {
            strcpy(home->lights[i].color, color);
            printf("Light '%s' color set to '%s'.\n", name, color);
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void setBrightness(SmartHome *home, const char *name, int brightness) {
    if (brightness < 0 || brightness > 100) {
        printf("Brightness must be between 0 and 100.\n");
        return;
    }
    
    for (int i = 0; i < home->count; i++) {
        if (strcmp(home->lights[i].name, name) == 0) {
            home->lights[i].brightness = brightness;
            printf("Light '%s' brightness set to %d%%.\n", name, brightness);
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void showLightStatus(SmartHome *home, const char *name) {
    for (int i = 0; i < home->count; i++) {
        if (strcmp(home->lights[i].name, name) == 0) {
            printf("Light '%s' is %s, Color: %s, Brightness: %d%%\n", 
                name, 
                home->lights[i].isOn ? "ON" : "OFF", 
                home->lights[i].color, 
                home->lights[i].brightness);
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void showAllLights(SmartHome *home) {
    for (int i = 0; i < home->count; i++) {
        showLightStatus(home, home->lights[i].name);
    }
}

int main() {
    SmartHome myHome;
    initialize(&myHome);
    
    addLight(&myHome, "Living Room");
    addLight(&myHome, "Bedroom");
    addLight(&myHome, "Kitchen");

    char command[50];
    printf("Welcome to Smart Home Light Control!\n");
    
    while (1) {
        printf("Enter command (toggle <light>, setcolor <light> <color>, setbrightness <light> <value>, status <light>, all, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove the newline character

        char *token = strtok(command, " ");
        if (token == NULL) continue;

        if (strcmp(token, "toggle") == 0) {
            token = strtok(NULL, " ");
            if (token != NULL) toggleLight(&myHome, token);
        } else if (strcmp(token, "setcolor") == 0) {
            char *lightName = strtok(NULL, " ");
            char *color = strtok(NULL, " ");
            if (lightName != NULL && color != NULL) {
                setColor(&myHome, lightName, color);
            }
        } else if (strcmp(token, "setbrightness") == 0) {
            char *lightName = strtok(NULL, " ");
            token = strtok(NULL, " ");
            if (lightName != NULL && token != NULL) {
                setBrightness(&myHome, lightName, atoi(token));
            }
        } else if (strcmp(token, "status") == 0) {
            token = strtok(NULL, " ");
            if (token != NULL) {
                showLightStatus(&myHome, token);
            }
        } else if (strcmp(token, "all") == 0) {
            showAllLights(&myHome);
        } else if (strcmp(token, "exit") == 0) {
            break;
        } else {
            printf("Unknown command: %s\n", token);
        }
    }

    return 0;
}