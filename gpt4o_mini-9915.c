//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10
#define MAX_COLOR_LENGTH 20

typedef struct {
    char name[30];
    int isOn;
    int brightness;
    char color[MAX_COLOR_LENGTH];
} SmartLight;

void initializeLights(SmartLight lights[], int count);
void printLightsStatus(SmartLight lights[], int count);
void turnLightOn(SmartLight* light);
void turnLightOff(SmartLight* light);
void setLightBrightness(SmartLight* light, int brightness);
void setLightColor(SmartLight* light, const char* color);
int getLightIndex(SmartLight lights[], int count, const char* name);

int main() {
    SmartLight lights[MAX_LIGHTS];
    int lightCount = MAX_LIGHTS;
    char command[100];
    
    initializeLights(lights, lightCount);
    
    printf("Smart Home Light Control\n");
    printf("Available commands: status, on <light_name>, off <light_name>, brightness <light_name> <level>, color <light_name> <color>, exit\n");
    
    while (1) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        
        char* token = strtok(command, " ");
        
        if (strcasecmp(token, "status") == 0) {
            printLightsStatus(lights, lightCount);
        } else if (strcasecmp(token, "on") == 0) {
            token = strtok(NULL, " \n");
            int index = getLightIndex(lights, lightCount, token);
            if (index != -1) {
                turnLightOn(&lights[index]);
                printf("Turned on %s\n", token);
            } else {
                printf("Light %s not found.\n", token);
            }
        } else if (strcasecmp(token, "off") == 0) {
            token = strtok(NULL, " \n");
            int index = getLightIndex(lights, lightCount, token);
            if (index != -1) {
                turnLightOff(&lights[index]);
                printf("Turned off %s\n", token);
            } else {
                printf("Light %s not found.\n", token);
            }
        } else if (strcasecmp(token, "brightness") == 0) {
            token = strtok(NULL, " ");
            int index = getLightIndex(lights, lightCount, token);
            if (index != -1) {
                token = strtok(NULL, " \n");
                if (token) {
                    int brightness = atoi(token);
                    setLightBrightness(&lights[index], brightness);
                    printf("Set brightness of %s to %d\n", token, brightness);
                } else {
                    printf("Please specify brightness level.\n");
                }
            } else {
                printf("Light %s not found.\n", token);
            }
        } else if (strcasecmp(token, "color") == 0) {
            token = strtok(NULL, " ");
            int index = getLightIndex(lights, lightCount, token);
            if (index != -1) {
                token = strtok(NULL, " \n");
                if (token) {
                    setLightColor(&lights[index], token);
                    printf("Set color of %s to %s\n", token, lights[index].color);
                } else {
                    printf("Please specify color.\n");
                }
            } else {
                printf("Light %s not found.\n", token);
            }
        } else if (strcasecmp(token, "exit") == 0) {
            break;
        } else {
            printf("Unknown command.\n");
        }
    }
    
    return 0;
}

void initializeLights(SmartLight lights[], int count) {
    for (int i = 0; i < count; i++) {
        sprintf(lights[i].name, "Light %d", i + 1);
        lights[i].isOn = 0;
        lights[i].brightness = 0;
        strcpy(lights[i].color, "White");
    }
}

void printLightsStatus(SmartLight lights[], int count) {
    for (int i = 0; i < count; i++) {
        printf("%s: %s, Brightness: %d, Color: %s\n", 
            lights[i].name, 
            lights[i].isOn ? "On" : "Off", 
            lights[i].brightness, 
            lights[i].color);
    }
}

void turnLightOn(SmartLight* light) {
    light->isOn = 1;
}

void turnLightOff(SmartLight* light) {
    light->isOn = 0;
}

void setLightBrightness(SmartLight* light, int brightness) {
    if (brightness >= 0 && brightness <= 100) {
        light->brightness = brightness;
    } else {
        printf("Brightness should be between 0 and 100.\n");
    }
}

void setLightColor(SmartLight* light, const char* color) {
    strncpy(light->color, color, MAX_COLOR_LENGTH - 1);
    light->color[MAX_COLOR_LENGTH - 1] = '\0'; // Ensure null termination
}

int getLightIndex(SmartLight lights[], int count, const char* name) {
    for (int i = 0; i < count; i++) {
        if (strcasecmp(lights[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}