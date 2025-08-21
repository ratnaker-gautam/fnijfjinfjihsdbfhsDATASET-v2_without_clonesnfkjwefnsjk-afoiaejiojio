//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

// Function declarations
void turnOnLight(const char *room);
void turnOffLight(const char *room);
void changeLightColor(const char *room, const char *color);
void checkLightStatus(const char *room);

// Status of the lights
struct Light {
    int isOn;
    char color[20];
};

struct Light romeoLight = {0, "none"};
struct Light julietLight = {0, "none"};

// Romeo's actions
void romeoActions() {
    printf("Romeo, yearning and forlorn, takes to the stage.\n");
    sleep(2);
    
    turnOnLight("Juliet's chamber");
    changeLightColor("Juliet's chamber", "soft pink");
    checkLightStatus("Juliet's chamber");
    
    printf("Romeo, emboldened, proclaims his love:\n");
    sleep(2);
    printf("O, Juliet! Thou mayest see my light aglow,\n");
    sleep(2);
}

// Juliet's actions
void julietActions() {
    printf("Juliet, with grace and beauty, responds in kind.\n");
    sleep(2);
    
    turnOnLight("Romeo's balcony");
    changeLightColor("Romeo's balcony", "golden hue");
    checkLightStatus("Romeo's balcony");

    printf("Juliet, with a twinkle in her eye, replies:\n");
    sleep(2);
    printf("O, Romeo, thou hast brightened my night!\n");
    sleep(2);
}

// Light control functions
void turnOnLight(const char *room) {
    if (room == "Juliet's chamber" && romeoLight.isOn == 0) {
        romeoLight.isOn = 1;
        printf("The light in %s flickers to life!\n", room);
    } else if (room == "Romeo's balcony" && julietLight.isOn == 0) {
        julietLight.isOn = 1;
        printf("The light in %s shines brightly!\n", room);
    } else {
        printf("The light in %s is already aglow.\n", room);
    }
}

void turnOffLight(const char *room) {
    if (room == "Juliet's chamber" && romeoLight.isOn == 1) {
        romeoLight.isOn = 0;
        printf("The light in %s fades away...\n", room);
    } else if (room == "Romeo's balcony" && julietLight.isOn == 1) {
        julietLight.isOn = 0;
        printf("The light in %s dims into the night.\n", room);
    } else {
        printf("The light in %s is already extinguished.\n", room);
    }
}

void changeLightColor(const char *room, const char *color) {
    if (room == "Juliet's chamber") {
        sprintf(romeoLight.color, "%s", color);
        printf("The light in %s glimmers in %s.\n", room, color);
    } else if (room == "Romeo's balcony") {
        sprintf(julietLight.color, "%s", color);
        printf("The light in %s bathes in %s.\n", room, color);
    }
}

void checkLightStatus(const char *room) {
    if (room == "Juliet's chamber") {
        printf("Is the light in %s on? %s.\n", room, romeoLight.isOn ? "Indeed" : "Alas, it is not");
    } else if (room == "Romeo's balcony") {
        printf("Is the light in %s on? %s.\n", room, julietLight.isOn ? "Indeed" : "Alas, it is not");
    }
}

// Main functioning as a stage for our actors
int main() {
    printf("In fair Verona, where we lay our scene...\n");
    sleep(2);

    romeoActions();
    sleep(3);
    julietActions();
    sleep(3);
    
    printf("But soft! What light through yonder window breaks?\n");
    sleep(2);
    printf("They share their love with the dimming lights...\n");
    
    turnOffLight("Juliet's chamber");
    turnOffLight("Romeo's balcony");
    
    printf("Thus, their love shines on...\n");
    printf("Until the night bids farewell, and morn brings new light.\n");

    return 0;
}