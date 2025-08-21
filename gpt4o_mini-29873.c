//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_LIGHTS 10

typedef struct {
    char name[30];
    int brightness; // 0 to 100
    int status; // 0 = OFF, 1 = ON
} Light;

Light lightArray[MAX_LIGHTS];
int lightCount = 0;

void initializeLights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        snprintf(lightArray[i].name, sizeof(lightArray[i].name), "Light %d", i + 1);
        lightArray[i].brightness = 0;
        lightArray[i].status = 0;
    }
    lightCount = MAX_LIGHTS;
}

void displayLights() {
    printf("\n=== Light Control ===\n");
    for (int i = 0; i < lightCount; i++) {
        printf("%s: %s, Brightness: %d%%\n", 
               lightArray[i].name, 
               lightArray[i].status ? "ON" : "OFF", 
               lightArray[i].brightness);
    }
    printf("======================\n");
}

void turnOnLight(int index) {
    if (index >= 0 && index < lightCount) {
        lightArray[index].status = 1;
        printf("%s turned ON.\n", lightArray[index].name);
    } else {
        printf("Invalid light index!\n");
    }
}

void turnOffLight(int index) {
    if (index >= 0 && index < lightCount) {
        lightArray[index].status = 0;
        lightArray[index].brightness = 0; // Turn off brightness
        printf("%s turned OFF.\n", lightArray[index].name);
    } else {
        printf("Invalid light index!\n");
    }
}

void setBrightness(int index, int brightness) {
    if (index >= 0 && index < lightCount) {
        if (brightness < 0 || brightness > 100) {
            printf("Brightness must be between 0 and 100!\n");
            return;
        }
        if (lightArray[index].status == 0) {
            printf("%s is OFF. Please turn it ON first.\n", lightArray[index].name);
            return;
        }
        lightArray[index].brightness = brightness;
        printf("Brightness of %s set to %d%%.\n", lightArray[index].name, brightness);
    } else {
        printf("Invalid light index!\n");
    }
}

void automateLighting() {
    printf("Automating lighting based on the time of day...\n");
    
    time_t now;
    struct tm *local;
    
    while (1) {
        time(&now);
        local = localtime(&now);
        
        if (local->tm_hour >= 18 && local->tm_hour < 22) { // Evening
            for (int i = 0; i < lightCount; i++) {
                turnOnLight(i);
                setBrightness(i, 80);
            }
        } else if (local->tm_hour >= 22 || local->tm_hour < 6) { // Night
            for (int i = 0; i < lightCount; i++) {
                setBrightness(i, 30);
            }
        } else { // Daytime
            for (int i = 0; i < lightCount; i++) {
                turnOffLight(i);
            }
        }
        sleep(60); // Check every minute
    }
}

int main() {
    initializeLights();
    
    int choice;
    int index, brightness;
    
    while (1) {
        displayLights();
        
        printf("1. Turn On Light\n");
        printf("2. Turn Off Light\n");
        printf("3. Set Brightness\n");
        printf("4. Automate Lighting\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter light index (0-%d): ", MAX_LIGHTS - 1);
                scanf("%d", &index);
                turnOnLight(index);
                break;
            case 2:
                printf("Enter light index (0-%d): ", MAX_LIGHTS - 1);
                scanf("%d", &index);
                turnOffLight(index);
                break;
            case 3:
                printf("Enter light index (0-%d): ", MAX_LIGHTS - 1);
                scanf("%d", &index);
                printf("Enter brightness (0-100): ");
                scanf("%d", &brightness);
                setBrightness(index, brightness);
                break;
            case 4:
                automateLighting();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
    
    return 0;
}