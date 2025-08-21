//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: active
// Smart Home Light Control Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ROOMS 10
#define MAX_LIGHTS_PER_ROOM 10
#define MAX_COMMANDS 20
#define MAX_COMMAND_LENGTH 20

typedef struct {
    char room[MAX_ROOMS][MAX_ROOMS];
    int lights[MAX_ROOMS][MAX_LIGHTS_PER_ROOM];
} SmartHome;

SmartHome home;

void initializeHome() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        for (int j = 0; j < MAX_LIGHTS_PER_ROOM; j++) {
            home.lights[i][j] = 0;
        }
    }
}

void printHome() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d:\n", i + 1);
        for (int j = 0; j < MAX_LIGHTS_PER_ROOM; j++) {
            if (home.lights[i][j] == 1) {
                printf("Light %d is on\n", j + 1);
            } else {
                printf("Light %d is off\n", j + 1);
            }
        }
    }
}

void addCommand(char* command) {
    for (int i = 0; i < MAX_COMMANDS; i++) {
        if (strlen(command) <= MAX_COMMAND_LENGTH) {
            strcpy(home.room[i], command);
            break;
        }
    }
}

void executeCommand(char* command) {
    for (int i = 0; i < MAX_COMMANDS; i++) {
        if (strcmp(command, home.room[i]) == 0) {
            printf("Executing command: %s\n", home.room[i]);
            break;
        }
    }
}

int main() {
    initializeHome();

    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter a command (up to %d characters): ", MAX_COMMAND_LENGTH);
        scanf("%s", input);

        addCommand(input);

        if (strcmp(input, "list") == 0) {
            printHome();
        } else if (strcmp(input, "on") == 0) {
            printf("Enter room number: ");
            int room;
            scanf("%d", &room);
            for (int i = 0; i < MAX_LIGHTS_PER_ROOM; i++) {
                home.lights[room - 1][i] = 1;
            }
        } else if (strcmp(input, "off") == 0) {
            printf("Enter room number: ");
            int room;
            scanf("%d", &room);
            for (int i = 0; i < MAX_LIGHTS_PER_ROOM; i++) {
                home.lights[room - 1][i] = 0;
            }
        } else {
            executeCommand(input);
        }
    }

    return 0;
}