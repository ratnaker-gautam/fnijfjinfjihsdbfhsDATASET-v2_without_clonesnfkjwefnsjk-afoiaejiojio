//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 50
#define MAX_HISTORY 10

typedef struct {
    char name[30];
    int altitude;
    int isFlying;
} AerialGoat;

void enchant_goat(AerialGoat* goat) {
    printf("Thou hast summoned thy Aerial Goat: %s!\n", goat->name);
    goat->altitude = 0;
    goat->isFlying = 0;
}

void soar(AerialGoat* goat) {
    if (goat->isFlying) {
        printf("The Aerial Goat is already soaring high at an altitude of %d feet!\n", goat->altitude);
    } else {
        goat->isFlying = 1;
        goat->altitude = 10; // Default altitude for initial flight
        printf("The Aerial Goat takes to the air, ascending to %d feet!\n", goat->altitude);
    }
}

void ascend(AerialGoat* goat, int feet) {
    if (!goat->isFlying) {
        printf("The Aerial Goat must first be summoned into the skies!\n");
    } else {
        goat->altitude += feet;
        printf("The Aerial Goat soars higher, reaching %d feet!\n", goat->altitude);
    }
}

void descend(AerialGoat* goat, int feet) {
    if (goat->isFlying) {
        if (goat->altitude - feet < 0) {
            goat->altitude = 0;
            goat->isFlying = 0;
            printf("The Aerial Goat gently descends and lands softly on the ground.\n");
        } else {
            goat->altitude -= feet;
            printf("The Aerial Goat descends gracefully to %d feet!\n", goat->altitude);
        }
    } else {
        printf("The Aerial Goat is not in flight!\n");
    }
}

void command_history(char history[][MAX_COMMAND_LENGTH], int count) {
    printf("The history of commands invoked:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, history[i]);
    }
}

int main() {
    AerialGoat myGoat = {"Galahad", 0, 0}; // Name of the drone
    char command[MAX_COMMAND_LENGTH];
    char history[MAX_HISTORY][MAX_COMMAND_LENGTH];
    int historyCount = 0;

    enchant_goat(&myGoat);

    while (1) {
        printf("\nInvoke thy command upon the Aerial Goat (soar, ascend <feet>, descend <feet>, history, or exit): ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove trailing newline

        if (strcmp(command, "soar") == 0) {
            soar(&myGoat);
            strcpy(history[historyCount++], command);
        } else if (strncmp(command, "ascend", 6) == 0) {
            int feet;
            sscanf(command + 7, "%d", &feet);
            ascend(&myGoat, feet);
            strcpy(history[historyCount++], command);
        } else if (strncmp(command, "descend", 7) == 0) {
            int feet;
            sscanf(command + 8, "%d", &feet);
            descend(&myGoat, feet);
            strcpy(history[historyCount++], command);
        } else if (strcmp(command, "history") == 0) {
            command_history(history, historyCount);
        } else if (strcmp(command, "exit") == 0) {
            printf("Farewell! The Aerial Goat returns to its humble abode.\n");
            break;
        } else {
            printf("Alas! That command is not known in this realm.\n");
        }

        // Limit command history to MAX_HISTORY
        if (historyCount >= MAX_HISTORY) {
            historyCount = MAX_HISTORY - 1;
            memmove(history, history + 1, sizeof(history[0]) * (MAX_HISTORY - 1));
        }
    }

    return 0;
}