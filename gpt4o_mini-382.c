//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define LIGHT_ON 1
#define LIGHT_OFF 0
#define DOOR_LOCKED 1
#define DOOR_UNLOCKED 0

typedef struct {
    int light_status;
    int door_status;
    time_t last_movement_time;
} SmartHome;

void initialize(SmartHome *home) {
    home->light_status = LIGHT_OFF;
    home->door_status = DOOR_LOCKED;
    home->last_movement_time = time(NULL);
}

void toggle_light(SmartHome *home) {
    if (home->light_status == LIGHT_OFF) {
        printf("💡 The lights are now ON!\n");
        home->light_status = LIGHT_ON;
    } else {
        printf("💡 The lights are now OFF!\n");
        home->light_status = LIGHT_OFF;
    }
}

void lock_door(SmartHome *home) {
    if (home->door_status == DOOR_UNLOCKED) {
        printf("🔒 The door is now LOCKED!\n");
        home->door_status = DOOR_LOCKED;
    } else {
        printf("🔒 The door is already LOCKED!\n");
    }
}

void unlock_door(SmartHome *home) {
    if (home->door_status == DOOR_LOCKED) {
        printf("🔓 The door is now UNLOCKED!\n");
        home->door_status = DOOR_UNLOCKED;
    } else {
        printf("🔓 The door is already UNLOCKED!\n");
    }
}

void detect_movement(SmartHome *home) {
    home->last_movement_time = time(NULL);
    printf("🚶‍♂️ Movement detected! Activating nightlife mode...\n");
    toggle_light(home);
}

void check_inactivity(SmartHome *home) {
    time_t current_time = time(NULL);
    double seconds_since_movement = difftime(current_time, home->last_movement_time);

    if (seconds_since_movement > 30) {
        printf("⌛ It's been too quiet. Turning off lights and locking the door...\n");
        toggle_light(home);
        lock_door(home);
    }
}

void display_status(SmartHome *home) {
    printf("🏡 Smart Home Status:\n");
    printf("🚪 Door is %s\n", home->door_status == DOOR_LOCKED ? "LOCKED" : "UNLOCKED");
    printf("💡 Lights are %s\n", home->light_status == LIGHT_ON ? "ON" : "OFF");
}

void simulate_home(SmartHome *home) {
    char command;

    while (1) {
        display_status(home);
        printf("\nEnter command (m: movement, l: toggle light, o: unlock door, c: lock door, q: quit): ");
        command = getchar();
        getchar(); // To consume the newline character.

        switch(command) {
            case 'm':
                detect_movement(home);
                break;
            case 'l':
                toggle_light(home);
                break;
            case 'o':
                unlock_door(home);
                break;
            case 'c':
                lock_door(home);
                break;
            case 'q':
                printf("📅 Closing Smart Home simulation. Goodbye!\n");
                exit(0);
                break;
            default:
                printf("❓ Unknown command! Please try again.\n");
        }

        check_inactivity(home);
        sleep(1); // Adding a short delay to simulate real-time operation.
    }
}

int main() {
    SmartHome myHome;
    initialize(&myHome);
    printf("🏠 Welcome to your Smart Home Automation!\n");
    simulate_home(&myHome);
    return 0;
}