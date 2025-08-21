//MISTRAL-7B DATASET v1.0 Category: Smart home automation ; Style: random
#include <stdio.h>
#include <stdlib.h>

typedef enum { OFF, LOW, MEDIUM, HIGH } FanSpeed;

struct SmartHome {
    char name[20];
    float temperature;
    int light;
    FanSpeed fan_speed;
};

void initializeSmartHome(struct SmartHome *room) {
    strcpy(room->name, "Living Room");
    room->temperature = 25.5;
    room->light = 300;
    room->fan_speed = OFF;
}

void updateSmartHome(struct SmartHome *room) {
    room->temperature += 0.1; // Simulate temperature increase
    room->light += 10;        // Simulate light increase
}

void controlFan(struct SmartHome *room) {
    if (room->temperature > 26.5)
        room->fan_speed = MEDIUM;
    else if (room->temperature > 25.5)
        room->fan_speed = LOW;
    else
        room->fan_speed = OFF;
}

int main() {
    struct SmartHome myRoom;
    initializeSmartHome(&myRoom);

    while (1) {
        updateSmartHome(&myRoom);
        printf("Room: %s\n", myRoom.name);
        printf("Temperature: %.2f°C\n", myRoom.temperature);
        printf("Light: %d lux\n", myRoom.light);
        printf("Fan speed: %s\n",
               (myRoom.fan_speed == OFF) ? "Off" :
               (myRoom.fan_speed == LOW) ? "Low" :
               (myRoom.fan_speed == MEDIUM) ? "Medium" : "High");
        controlFan(&myRoom);
        printf("Fan speed changed to: %s\n\n",
               (myRoom.fan_speed == OFF) ? "Off" :
               (myRoom.fan_speed == LOW) ? "Low" :
               (myRoom.fan_speed == MEDIUM) ? "Medium" : "High");
        sleep(5); // Wait for 5 seconds before updating again
    }

    return 0;
}