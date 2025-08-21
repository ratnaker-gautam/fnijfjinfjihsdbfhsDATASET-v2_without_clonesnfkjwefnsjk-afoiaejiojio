//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LIGHTS 10

typedef struct {
    char name[20];
    int brightness; // from 0 to 100
    int status;     // 0: off, 1: on
} Light;

Light lights[MAX_LIGHTS];
int lightCount = 0;

void introduce_lights() {
    printf("\nWelcome to the Romantic Light Control System.\n");
    printf("Here is the list of lights that can be controlled, my love:\n");
    for (int i = 0; i < lightCount; i++) {
        printf("%d. %s (Brightness: %d%%, Status: %s)\n", 
            i + 1, 
            lights[i].name, 
            lights[i].brightness, 
            lights[i].status == 1 ? "On" : "Off");
    }
}

void turn_on_light(int index) {
    lights[index].status = 1;
    printf("Oh, how romantic! The light \"%s\" is now glowing brightly! 💡\n", lights[index].name);
}

void turn_off_light(int index) {
    lights[index].status = 0;
    printf("Alas, the light \"%s\" has dimmed, leaving a soft glow in its place... 🌑\n", lights[index].name);
}

void adjust_brightness(int index, int brightness) {
    if (brightness < 0) brightness = 0;
    if (brightness > 100) brightness = 100;

    lights[index].brightness = brightness;
    printf("The light \"%s\" now twinkles at %d%% brightness, like the stars in our love. ✨\n", lights[index].name, brightness);
}

void romantic_mode() {
    for (int i = 0; i < lightCount; i++) {
        if (lights[i].status == 1) {
            adjust_brightness(i, 30);
        }
    }
    printf("\nAh! We are now in romantic mode, leaving only a gentle embrace of light throughout the room! 💖\n");
}

void read_user_input() {
    char command[256];
    int index, brightness;

    while (1) {
        introduce_lights();
        printf("\nWhisper a command for your lovely lights: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // remove newline

        if (strncmp(command, "turn on", 8) == 0) {
            sscanf(command + 8, "%d", &index);
            if (index > 0 && index <= lightCount) {
                turn_on_light(index - 1);
            } else {
                printf("Oh dear, there seems to be no such light...\n");
            }
        } else if (strncmp(command, "turn off", 9) == 0) {
            sscanf(command + 9, "%d", &index);
            if (index > 0 && index <= lightCount) {
                turn_off_light(index - 1);
            } else {
                printf("Oh dear, there seems to be no such light...\n");
            }
        } else if (strncmp(command, "brightness", 10) == 0) {
            sscanf(command + 11, "%d %d", &index, &brightness);
            if (index > 0 && index <= lightCount) {
                adjust_brightness(index - 1, brightness);
            } else {
                printf("Oh dear, there seems to be no such light...\n");
            }
        } else if (strncmp(command, "romantic mode", 13) == 0) {
            romantic_mode();
        } else if (strncmp(command, "exit", 4) == 0) {
            printf("Our time together has come to an end, but the lights will always remember our moments. Goodbye... 💔\n");
            break;
        } else {
            printf("Darling, I didn’t quite catch that. Please try again.\n");
        }

        sleep(1);
    }
}

void setup_lights() {
    strcpy(lights[0].name, "Candlelight");
    lights[0].brightness = 70; 
    lights[0].status = 1; 
    
    strcpy(lights[1].name, "Fairy Light");
    lights[1].brightness = 50; 
    lights[1].status = 1;
    
    strcpy(lights[2].name, "Romantic RGB");
    lights[2].brightness = 80; 
    lights[2].status = 0; 

    lightCount = 3;
}

int main() {
    setup_lights();
    read_user_input();
    return 0;
}