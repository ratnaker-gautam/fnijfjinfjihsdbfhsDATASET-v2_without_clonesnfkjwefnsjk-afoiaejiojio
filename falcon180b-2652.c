//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_LIGHTS 10

typedef struct {
    char name[20];
    int brightness;
    int color;
} Light;

Light lights[MAX_LIGHTS];

void init() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].brightness = 0;
        lights[i].color = 0;
    }
}

void setLight(int index, char* name, int brightness, int color) {
    strcpy(lights[index].name, name);
    lights[index].brightness = brightness;
    lights[index].color = color;
}

void turnOn(int index) {
    lights[index].brightness = 100;
}

void turnOff(int index) {
    lights[index].brightness = 0;
}

void changeColor(int index, int color) {
    lights[index].color = color;
}

void printLights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].brightness > 0) {
            printf("%s: %d%%, color: %d\n", lights[i].name, lights[i].brightness, lights[i].color);
        }
    }
}

int main() {
    init();
    setLight(0, "Living Room", 50, 1);
    setLight(1, "Kitchen", 100, 2);
    setLight(2, "Bedroom", 75, 3);

    while (1) {
        system("clear");
        printLights();
        printf("\nEnter command: ");
        char command[50];
        scanf("%s", command);

        if (!strcmp(command, "on")) {
            int index;
            printf("Enter light index: ");
            scanf("%d", &index);
            turnOn(index);
        } else if (!strcmp(command, "off")) {
            int index;
            printf("Enter light index: ");
            scanf("%d", &index);
            turnOff(index);
        } else if (!strcmp(command, "color")) {
            int index, color;
            printf("Enter light index: ");
            scanf("%d", &index);
            printf("Enter color (1-3): ");
            scanf("%d", &color);
            changeColor(index, color);
        } else if (!strcmp(command, "exit")) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}