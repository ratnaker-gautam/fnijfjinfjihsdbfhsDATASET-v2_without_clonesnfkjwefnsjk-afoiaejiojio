//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_DEVICES 10
#define NAME_SIZE 30

typedef struct {
    char name[NAME_SIZE];
    int status; // 0: off, 1: on
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int deviceCount = 0;

void addDevice(const char *name) {
    if (deviceCount < MAX_DEVICES) {
        strcpy(devices[deviceCount].name, name);
        devices[deviceCount].status = 0; // device initialized as OFF
        deviceCount++;
        printf("🚀 Device '%s' added successfully!\n", name);
    } else {
        printf("⚠️ Unable to add device: Maximum limit reached!\n");
    }
}

void toggleDevice(const char *name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].status = !devices[i].status;
            printf("🔄 Device '%s' is now %s!\n", 
                   name, 
                   devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("❌ Device '%s' not found!\n", name);
}

void statusReport() {
    printf("\n📊 Smart Home Device Status Report:\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("    - %s: %s\n", 
               devices[i].name, 
               devices[i].status ? "ON" : "OFF");
    }
}

void scheduleDevice(const char *name, int hour, int minute) {
    time_t rawtime;
    struct tm *timeinfo;
    
    time(&rawtime);
    timeinfo = localtime(&rawtime);

    int currentHour = timeinfo->tm_hour;
    int currentMinute = timeinfo->tm_min;

    while (1) {
        time(&rawtime);
        timeinfo = localtime(&rawtime);
        currentHour = timeinfo->tm_hour;
        currentMinute = timeinfo->tm_min;

        if (currentHour == hour && currentMinute == minute) {
            toggleDevice(name);
            break; // Schedule the toggle and exit
        }
        sleep(30); // Check every 30 seconds
    }
}

void greetUser() {
    printf("🌟 Welcome to your Smart Home Automation System! 🌟\n");
    printf("📡 Ready to manage your smart devices at your command!\n");
}

int main() {
    greetUser();

    addDevice("Living Room Light");
    addDevice("Kitchen Light");
    addDevice("Hallway Sensor");
    addDevice("Garage Door");
    addDevice("Thermostat");

    toggleDevice("Living Room Light");
    sleep(1);
    toggleDevice("Kitchen Light");

    statusReport();

    printf("⏰ Scheduling the Living Room Light to toggle at 14:30...\n");
    // Note: In a real environment, you'd have a mechanism to run this in a separate thread.
    // For simplicity, we're simulating it in a blocking way.
    if (fork() == 0) {
        scheduleDevice("Living Room Light", 14, 30);
        exit(0);
    }

    // Simulate user interaction
    sleep(10); // Simulated wait
    toggleDevice("Garage Door");
    sleep(1);
    statusReport();
    
    printf("💡 All actions completed! Enjoy your automated living!\n");
    return 0;
}