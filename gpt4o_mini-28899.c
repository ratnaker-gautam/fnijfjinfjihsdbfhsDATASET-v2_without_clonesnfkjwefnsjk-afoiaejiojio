//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

typedef struct Device {
    char name[20];
    int state; // 0 for off, 1 for on
} Device;

void initializeDevice(Device *device, const char *name) {
    strncpy(device->name, name, sizeof(device->name) - 1);
    device->state = 0;
}

void powerOn(Device *device) {
    if (device->state == 0) {
        device->state = 1;
        printf("%s: O, sweet light! Thy warmth doth fill my soul!\n", device->name);
    }
}

void powerOff(Device *device) {
    if (device->state == 1) {
        device->state = 0;
        printf("%s: Away, darkness! For I shall not succumb to thy cold embrace!\n", device->name);
    }
}

void status(Device *device) {
    printf("%s: I am %s!\n", device->name, device->state ? "illuminated" : "in the shadows");
}

void embrace(Device *d1, Device *d2) {
    printf("%s and %s: Together we shall unite, and in harmony shall our energies ignite!\n", d1->name, d2->name);
    powerOn(d1);
    powerOn(d2);
}

void feud(Device *d1, Device *d2) {
    printf("%s and %s: Our feud doth blind us from the light!\n", d1->name, d2->name);
    powerOff(d1);
    powerOff(d2);
}

void timePasses() {
    printf("Time doth pass...\n");
    sleep(1); // simulating the passage of time
}

int main() {
    // Montague's device
    Device montague;
    initializeDevice(&montague, "Montague");

    // Capulet's device
    Device capulet;
    initializeDevice(&capulet, "Capulet");

    printf("In fair Verona, where we lay our scene...\n");

    // Set the stage
    timePasses();
    status(&montague);
    status(&capulet);

    timePasses();
    embrace(&montague, &capulet); // Devices try to unite

    timePasses();
    status(&montague);
    status(&capulet);

    timePasses();
    printf("But lo! A misunderstanding arises...\n");
    feud(&montague, &capulet); // Devices in conflict

    timePasses();
    status(&montague);
    status(&capulet);

    timePasses();
    printf("Yet, can love conquer spite?\n");
    embrace(&montague, &capulet); // Reunion of devices

    timePasses();
    printf("As dawn breaks, a truce is declared...\n");
    status(&montague);
    status(&capulet);

    timePasses();
    printf("All is well in the world of smart devices!\n");
    
    return 0;
}