//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_COLOR_NAME 20

typedef struct {
    char name[MAX_COLOR_NAME];
    int isOn;
    char color[MAX_COLOR_NAME];
} Room;

Room rooms[MAX_ROOMS];
int roomCount = 0;

void addRoom(const char *name) {
    if (roomCount < MAX_ROOMS) {
        strcpy(rooms[roomCount].name, name);
        rooms[roomCount].isOn = 0;  // Initially off
        strcpy(rooms[roomCount].color, "White");  // Default color
        roomCount++;
        printf("Room '%s' added successfully!\n", name);
    } else {
        printf("Maximum number of rooms reached!\n");
    }
}

void toggleLight(int index) {
    if (index < roomCount) {
        rooms[index].isOn = !rooms[index].isOn;
        printf("The lights in '%s' are now %s!\n", rooms[index].name, 
            rooms[index].isOn ? "ON" : "OFF");
    } else {
        printf("Room index %d does not exist!\n", index);
    }
}

void changeColor(int index, const char *color) {
    if (index < roomCount) {
        strcpy(rooms[index].color, color);
        printf("The light color in '%s' has been changed to %s!\n", 
            rooms[index].name, color);
    } else {
        printf("Room index %d does not exist!\n", index);
    }
}

void displayStatus() {
    printf("\n--- Smart Home Light Control Status ---\n");
    for (int i = 0; i < roomCount; i++) {
        printf("Room: %s | Status: %s | Color: %s\n", 
            rooms[i].name, 
            rooms[i].isOn ? "ON" : "OFF", 
            rooms[i].color);
    }
    printf("---------------------------------------\n");
}

void scheduleLighting(int index, const char *timeString) {
    struct tm timeinfo;
    strptime(timeString, "%H:%M", &timeinfo);
    time_t scheduleTime = mktime(&timeinfo);
    time_t currentTime = time(NULL);

    if (difftime(scheduleTime, currentTime) > 0 && index < roomCount) {
        printf("The lights in '%s' are scheduled to turn ON at %s\n", 
            rooms[index].name, timeString);
        sleep(difftime(scheduleTime, currentTime));
        toggleLight(index);
    } else {
        printf("Invalid schedule time or room index %d does not exist!\n", index);
    }
}

int main() {
    int choice, roomIndex;
    char roomName[MAX_COLOR_NAME];
    char color[MAX_COLOR_NAME];
    char scheduleTime[6];

    // Adding default rooms
    addRoom("Living Room");
    addRoom("Bedroom");
    addRoom("Kitchen");
    addRoom("Bathroom");

    do {
        printf("\nWelcome to Your Smart Home Light Control!\n");
        printf("1. Toggle Light\n");
        printf("2. Change Color\n");
        printf("3. Display Status\n");
        printf("4. Schedule Light\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter room index (0 to %d): ", roomCount - 1);
                scanf("%d", &roomIndex);
                toggleLight(roomIndex);
                break;
            case 2:
                printf("Enter room index (0 to %d): ", roomCount - 1);
                scanf("%d", &roomIndex);
                printf("Enter new color: ");
                scanf("%s", color);
                changeColor(roomIndex, color);
                break;
            case 3:
                displayStatus();
                break;
            case 4:
                printf("Enter room index (0 to %d): ", roomCount - 1);
                scanf("%d", &roomIndex);
                printf("Enter schedule time (HH:MM): ");
                scanf("%5s", scheduleTime);
                scheduleLighting(roomIndex, scheduleTime);
                break;
            case 5:
                printf("Exiting Smart Home Light Control. Have a bright day!\n");
                break;
            default:
                printf("Invalid selection! Please choose again.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}