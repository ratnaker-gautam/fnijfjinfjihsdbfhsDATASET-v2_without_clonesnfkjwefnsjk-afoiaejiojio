//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_ROOMS 10
#define MAX_DEVICES 10
#define MAX_SCHEDULES 10

typedef struct {
    char name[50];
    bool on;
} Device;

typedef struct {
    int hour;
    int minute;
    bool on;
} Schedule;

typedef struct {
    char name[50];
    Device devices[MAX_DEVICES];
    Schedule schedules[MAX_SCHEDULES];
} Room;

void createDevice(Device* device, char* name) {
    strcpy(device->name, name);
    device->on = false;
}

void createSchedule(Schedule* schedule, int hour, int minute, bool on) {
    schedule->hour = hour;
    schedule->minute = minute;
    schedule->on = on;
}

void createRoom(Room* room, char* name) {
    strcpy(room->name, name);
    for (int i = 0; i < MAX_DEVICES; i++) {
        createDevice(&room->devices[i], "");
    }
    for (int i = 0; i < MAX_SCHEDULES; i++) {
        createSchedule(&room->schedules[i], 0, 0, false);
    }
}

void printDevice(Device device) {
    printf("%s: %s\n", device.name, device.on? "On" : "Off");
}

void printSchedule(Schedule schedule) {
    printf("%02d:%02d - %s\n", schedule.hour, schedule.minute, schedule.on? "On" : "Off");
}

void printRoom(Room room) {
    printf("Room: %s\n", room.name);
    for (int i = 0; i < MAX_DEVICES; i++) {
        printDevice(room.devices[i]);
    }
    for (int i = 0; i < MAX_SCHEDULES; i++) {
        printSchedule(room.schedules[i]);
    }
}

int main() {
    srand(time(NULL));
    Room livingRoom;
    createRoom(&livingRoom, "Living Room");
    createDevice(&livingRoom.devices[0], "Lamp");
    createDevice(&livingRoom.devices[1], "TV");
    createDevice(&livingRoom.devices[2], "Fan");
    createSchedule(&livingRoom.schedules[0], 7, 0, true);
    createSchedule(&livingRoom.schedules[1], 18, 0, true);
    createSchedule(&livingRoom.schedules[2], 22, 0, false);
    printRoom(livingRoom);
    return 0;
}