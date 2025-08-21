//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: introspective
// Behold, the master orchestrator of your humble abode's illumination!

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// The very essence of our wise overseer, the Light Controller!
typedef struct {
    uint8_t id;                 // A unique identifier for each light
    char *name;                // A friendly moniker for identification
    uint8_t brightness;        // Intensity measured in the enlightening spectrum
    uint8_t state;             // An indicator of the light's current status (on/off)
    int16_t x, y, z;          // Coordinates for spatial awareness within the abode
} LightController;

// Our trusted companions, the individual lights!
LightController lights[] = {
    {1, "Living Room Lamp", 100, 0, 0, 0, 0},
    {2, "Kitchen Chandelier", 75, 0, 0, 0, 0},
    {3, "Bedroom Nightlight", 25, 0, 0, 0, 0}
};

// The esteemed gateway to our humble abode
void WelcomeToTheSmartHome() {
    printf("Welcome to your Smart Home, where illumination dances at your fingertips!\n");
    printf("Please enter commands to control your lights or 'q' to exit:\n");
}

// The radiant command interpreter, translating mortal desires into luminous actions
void InterpretCommands() {
    char command[20];
    while (1) {
        printf("> ");
        scanf("%s", command);
        switch (command[0]) {
            case 'q': exit(0);
            case 'o': TurnOnLight(); break;
            case 'f': TurnOffLight(); break;
            case 'b': SetBrightness(); break;
            case 'l': ListLights(); break;
            default: printf("Unrecognized command. Please try again.\n");
        }
    }
}

// An enchanting ritual to summon the light's presence
void TurnOnLight() {
    int id;
    printf("Enter the ID of the light to turn on: ");
    scanf("%d", &id);
    if (id >= 1 && id <= 3) {
        lights[id-1].state = 1;
        printf("Light %d (%s) turned on.\n", id, lights[id-1].name);
    } else {
        printf("Invalid light ID. Please try again.\n");
    }
}

// A somber ceremony to banish the light's presence
void TurnOffLight() {
    int id;
    printf("Enter the ID of the light to turn off: ");
    scanf("%d", &id);
    if (id >= 1 && id <= 3) {
        lights[id-1].state = 0;
        printf("Light %d (%s) turned off.\n", id, lights[id-1].name);
    } else {
        printf("Invalid light ID. Please try again.\n");
    }
}

// A delicate act of balance, adjusting the light's intensity
void SetBrightness() {
    int id, brightness;
    printf("Enter the ID of the light you wish to adjust: ");
    scanf("%d", &id);
    printf("Enter the desired brightness (0-100): ");
    scanf("%d", &brightness);
    if (id >= 1 && id <= 3) {
        lights[id-1].brightness = brightness;
        printf("Light %d (%s) brightness set to %d.\n", id, lights[id-1].name, brightness);
    } else {
        printf("Invalid light ID. Please try again.\n");
    }
}

// A grand tapestry of illumination, presenting an overview of the abode's lights
void ListLights() {
    printf("%2s%-15s%-10s%-5s\n", "ID", "Name", "Brightness", "State");
    for (int i = 0; i < 3; i++) {
        printf("%2d%-15s%-10d%-5s\n", lights[i].id, lights[i].name, lights[i].brightness, lights[i].state ? "ON" : "OFF");
    }
}

int main() {
    WelcomeToTheSmartHome();
    InterpretCommands();
    return 0;
}