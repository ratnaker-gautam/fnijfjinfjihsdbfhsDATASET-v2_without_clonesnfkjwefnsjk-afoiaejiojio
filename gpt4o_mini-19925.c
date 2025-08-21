//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LIGHT_BULBS 10
#define LIGHT_ON "ON"
#define LIGHT_OFF "OFF"

typedef struct {
    int id;
    char state[4]; // 'ON' or 'OFF'
    char name[20];
} LightBulb;

void initializeLightBulb(LightBulb *bulb, int id, const char *name) {
    bulb->id = id;
    strcpy(bulb->state, LIGHT_OFF);
    strncpy(bulb->name, name, sizeof(bulb->name) - 1);
    bulb->name[sizeof(bulb->name) - 1] = '\0'; 
}

void printMenu() {
    printf("\n=============================\n");
    printf("  🎉 Smart Home Light Control 🎉\n");
    printf("=============================\n");
    printf("1. Turn light ON\n");
    printf("2. Turn light OFF\n");
    printf("3. Show light status\n");
    printf("4. Quit\n");
    printf("=============================\n");
    printf("Choose an option (1-4): ");
}

void turnLightOn(LightBulb *bulb) {
    if (strcmp(bulb->state, LIGHT_ON) == 0) {
        printf("🤦‍♂️ Light %s is already ON! It’s just sitting there like a happy little sun!\n", bulb->name);
    } else {
        strcpy(bulb->state, LIGHT_ON);
        printf("💡 Light %s is now ON! Let there be light... and mood!\n", bulb->name);
    }
}

void turnLightOff(LightBulb *bulb) {
    if (strcmp(bulb->state, LIGHT_OFF) == 0) {
        printf("🤷‍♀️ Light %s is already OFF! It’s pretending to be a ninja!\n", bulb->name);
    } else {
        strcpy(bulb->state, LIGHT_OFF);
        printf("😴 Light %s is now OFF. Time for it to dream about brighter days!\n", bulb->name);
    }
}

void showStatus(LightBulb *bulb) {
    printf("✨ Light %s is currently %s.\n", bulb->name, bulb->state);
}

int main() {
    LightBulb bulbs[MAX_LIGHT_BULBS];

    // Set up the light bulbs with silly names
    initializeLightBulb(&bulbs[0], 0, "Disco Ball");
    initializeLightBulb(&bulbs[1], 1, "Cozy Corner");
    initializeLightBulb(&bulbs[2], 2, "Workaholic");
    initializeLightBulb(&bulbs[3], 3, "Night Owl");
    initializeLightBulb(&bulbs[4], 4, "Happy Feet");

    int choice;
    while (1) {
        printMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Choose a light bulb (0-4): ");
                int onID;
                scanf("%d", &onID);
                if (onID >= 0 && onID < MAX_LIGHT_BULBS) {
                    turnLightOn(&bulbs[onID]);
                } else {
                    printf("🚫 Invalid bulb ID! Try again, oh curious human!\n");
                }
                break;

            case 2:
                printf("Choose a light bulb (0-4): ");
                int offID;
                scanf("%d", &offID);
                if (offID >= 0 && offID < MAX_LIGHT_BULBS) {
                    turnLightOff(&bulbs[offID]);
                } else {
                    printf("🚫 Invalid bulb ID! Did it just vanish into a black hole?\n");
                }
                break;

            case 3:
                printf("Choose a light bulb (0-4): ");
                int statusID;
                scanf("%d", &statusID);
                if (statusID >= 0 && statusID < MAX_LIGHT_BULBS) {
                    showStatus(&bulbs[statusID]);
                } else {
                    printf("🚫 Invalid bulb ID! Don’t make it sad, choose wisely!\n");
                }
                break;

            case 4:
                printf("🚪 Exiting the light control panel. Remember, don't forget to turn off your lights! 🌙\n");
                exit(0);

            default:
                printf("🚫 Invalid option! You can’t just click random buttons, my friend!\n");
        }
        sleep(2); // Pause for effect (and awkward silence)
    }
    return 0;
}