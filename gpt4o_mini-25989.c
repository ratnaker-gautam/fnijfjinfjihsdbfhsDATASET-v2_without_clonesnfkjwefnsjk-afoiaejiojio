//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int is_on;
} SmartDevice;

void romance_mode(SmartDevice *devices, int device_count) {
    printf("As the sun sets, the devices awaken...\n");
    for (int i = 0; i < device_count; i++) {
        if (devices[i].is_on) {
            printf("%s softly glows, illuminating the room with a warm light.\n", devices[i].name);
        }
    }
    
    printf("Let the music play softly, wrapping the air in sweet melodies...\n");
    // Simulate music playing
    sleep(2);
    printf("The temperature adjusts, cradling you in a gentle embrace.\n");
    // Assume temperature adjustment here
    
    printf("A romantic dinner awaits, as the kitchen prepares a feast...\n");
    sleep(2);
    printf("The table is set beautifully, waiting for the two of you...\n");
}

void initialize_devices(SmartDevice *devices, int *device_count) {
    strcpy(devices[0].name, "Living Room Lights");
    devices[0].is_on = 1;

    strcpy(devices[1].name, "Sound System");
    devices[1].is_on = 1;

    strcpy(devices[2].name, "Thermostat");
    devices[2].is_on = 1;

    strcpy(devices[3].name, "Kitchen Oven");
    devices[3].is_on = 1;

    *device_count = 4;
}

void romantic_evening(SmartDevice *devices, int device_count) {
    printf("\nPreparing for a romantic evening...\n");
    romance_mode(devices, device_count);
    printf("The ambiance is perfect. It's time to enjoy your evening together.\n");
}

int main() {
    SmartDevice devices[MAX_DEVICES];
    int device_count = 0;

    initialize_devices(devices, &device_count);
    
    printf("Welcome to your Romantic Smart Home Automation.\n");
    printf("As the evening approaches, your devices are ready to set the mood...\n");
    
    romantic_evening(devices, device_count);

    printf("\nEnd of the evening. All devices will return to their slumber now...\n");
    for (int i = 0; i < device_count; i++) {
        devices[i].is_on = 0;
        printf("%s fades away into darkness.\n", devices[i].name);
    }

    printf("Goodnight, sweet dreams await.\n");
    
    return 0;
}