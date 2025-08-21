//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100
#define DEVICE_NAME_LEN 50

typedef enum {
    LIGHT,
    THERMOSTAT,
    SECURITY_CAMERA,
    DOORBELL
} DeviceType;

typedef struct {
    char name[DEVICE_NAME_LEN];
    DeviceType type;
    int is_on;
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int device_count;
} SmartHome;

void initialize_smart_home(SmartHome *home) {
    home->device_count = 0;
}

int add_device(SmartHome *home, const char *name, DeviceType type) {
    if (home->device_count >= MAX_DEVICES) {
        printf("Cannot add more devices. Limit reached!\n");
        return -1;
    }
    strcpy(home->devices[home->device_count].name, name);
    home->devices[home->device_count].type = type;
    home->devices[home->device_count].is_on = 0; // Initially off
    home->device_count++;
    return 0;
}

void list_devices(SmartHome *home) {
    printf("List of Smart Devices:\n");
    for (int i = 0; i < home->device_count; i++) {
        printf("%d: %s [%s] - %s\n", i + 1,
            home->devices[i].name,
            home->devices[i].type == LIGHT ? "Light" :
            home->devices[i].type == THERMOSTAT ? "Thermostat" :
            home->devices[i].type == SECURITY_CAMERA ? "Security Camera" : "Doorbell",
            home->devices[i].is_on ? "ON" : "OFF");
    }
}

void toggle_device(SmartHome *home, int index) {
    if (index < 0 || index >= home->device_count) {
        printf("Invalid device index.\n");
        return;
    }
    home->devices[index].is_on = !home->devices[index].is_on;
    printf("%s is now %s.\n", home->devices[index].name, home->devices[index].is_on ? "ON" : "OFF");
}

void control_light(SmartHome *home, const char *action) {
    for (int i = 0; i < home->device_count; i++) {
        if (home->devices[i].type == LIGHT) {
            if (strcmp(action, "ON") == 0) {
                home->devices[i].is_on = 1;
                printf("Turning on light: %s\n", home->devices[i].name);
            } else if (strcmp(action, "OFF") == 0) {
                home->devices[i].is_on = 0;
                printf("Turning off light: %s\n", home->devices[i].name);
            }
        }
    }
}

void set_thermostat(SmartHome *home, int temperature) {
    for (int i = 0; i < home->device_count; i++) {
        if (home->devices[i].type == THERMOSTAT) {
            printf("Setting thermostat (%s) to %d degrees.\n", home->devices[i].name, temperature);
            return;
        }
    }
    printf("No thermostat device found!\n");
}

void activate_security_camera(SmartHome *home) {
    for (int i = 0; i < home->device_count; i++) {
        if (home->devices[i].type == SECURITY_CAMERA) {
            printf("Activating security camera: %s\n", home->devices[i].name);
            return;
        }
    }
    printf("No security camera found!\n");
}

void ring_doorbell(SmartHome *home) {
    for (int i = 0; i < home->device_count; i++) {
        if (home->devices[i].type == DOORBELL) {
            printf("Ringing doorbell: %s\n", home->devices[i].name);
            return;
        }
    }
    printf("No doorbell found!\n");
}

int main() {
    SmartHome myHome;
    initialize_smart_home(&myHome);
    
    add_device(&myHome, "Living Room Light", LIGHT);
    add_device(&myHome, "Bedroom Thermostat", THERMOSTAT);
    add_device(&myHome, "Front Door Camera", SECURITY_CAMERA);
    add_device(&myHome, "Main Doorbell", DOORBELL);

    int choice;
    do {
        printf("\nSmart Home Control Menu:\n");
        printf("1. List Devices\n");
        printf("2. Toggle Device\n");
        printf("3. Control Lights\n");
        printf("4. Set Thermostat\n");
        printf("5. Activate Security Camera\n");
        printf("6. Ring Doorbell\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                list_devices(&myHome);
                break;
            case 2: {
                int index;
                printf("Enter device index to toggle: ");
                scanf("%d", &index);
                toggle_device(&myHome, index - 1);
                break;
            }
            case 3: {
                char action[4];
                printf("Enter action (ON/OFF): ");
                scanf("%s", action);
                control_light(&myHome, action);
                break;
            }
            case 4: {
                int temp;
                printf("Enter desired temperature: ");
                scanf("%d", &temp);
                set_thermostat(&myHome, temp);
                break;
            }
            case 5:
                activate_security_camera(&myHome);
                break;
            case 6:
                ring_doorbell(&myHome);
                break;
            case 7:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    } while (choice != 7);
    
    return 0;
}