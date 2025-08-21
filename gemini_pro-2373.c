//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Create a struct to represent a smart home device.
typedef struct {
    char *name;
    char *type;
    int state; // 0 for off, 1 for on
} smart_home_device;

// Create a function to create a new smart home device.
smart_home_device *create_smart_home_device(char *name, char *type, int state) {
    smart_home_device *device = malloc(sizeof(smart_home_device));
    device->name = malloc(strlen(name) + 1);
    strcpy(device->name, name);
    device->type = malloc(strlen(type) + 1);
    strcpy(device->type, type);
    device->state = state;
    return device;
}

// Create a function to print the details of a smart home device.
void print_smart_home_device(smart_home_device *device) {
    printf("Name: %s\n", device->name);
    printf("Type: %s\n", device->type);
    printf("State: %d\n", device->state);
}

// Create a function to turn on a smart home device.
void turn_on_smart_home_device(smart_home_device *device) {
    device->state = 1;
}

// Create a function to turn off a smart home device.
void turn_off_smart_home_device(smart_home_device *device) {
    device->state = 0;
}

// Create a function to toggle the state of a smart home device.
void toggle_smart_home_device(smart_home_device *device) {
    device->state = !device->state;
}

// Create a function to create a smart home.
typedef struct {
    char *name;
    int num_devices;
    smart_home_device **devices;
} smart_home;

smart_home *create_smart_home(char *name, int num_devices) {
    smart_home *home = malloc(sizeof(smart_home));
    home->name = malloc(strlen(name) + 1);
    strcpy(home->name, name);
    home->num_devices = num_devices;
    home->devices = malloc(sizeof(smart_home_device *) * num_devices);
    return home;
}

// Create a function to print the details of a smart home.
void print_smart_home(smart_home *home) {
    printf("Name: %s\n", home->name);
    printf("Number of devices: %d\n", home->num_devices);
    for (int i = 0; i < home->num_devices; i++) {
        print_smart_home_device(home->devices[i]);
    }
}

// Create a function to add a smart home device to a smart home.
void add_smart_home_device(smart_home *home, smart_home_device *device) {
    home->devices[home->num_devices++] = device;
}

// Create a function to remove a smart home device from a smart home.
void remove_smart_home_device(smart_home *home, smart_home_device *device) {
    for (int i = 0; i < home->num_devices; i++) {
        if (home->devices[i] == device) {
            for (int j = i + 1; j < home->num_devices; j++) {
                home->devices[j - 1] = home->devices[j];
            }
            home->num_devices--;
            break;
        }
    }
}

// Create a function to turn on all of the smart home devices in a smart home.
void turn_on_all_smart_home_devices(smart_home *home) {
    for (int i = 0; i < home->num_devices; i++) {
        turn_on_smart_home_device(home->devices[i]);
    }
}

// Create a function to turn off all of the smart home devices in a smart home.
void turn_off_all_smart_home_devices(smart_home *home) {
    for (int i = 0; i < home->num_devices; i++) {
        turn_off_smart_home_device(home->devices[i]);
    }
}

// Create a function to toggle the state of all of the smart home devices in a smart home.
void toggle_all_smart_home_devices(smart_home *home) {
    for (int i = 0; i < home->num_devices; i++) {
        toggle_smart_home_device(home->devices[i]);
    }
}

// Create a main function to test the smart home automation program.
int main() {
    // Create a new smart home.
    smart_home *home = create_smart_home("My Smart Home", 3);

    // Create three new smart home devices.
    smart_home_device *device1 = create_smart_home_device("Light", "Light", 0);
    smart_home_device *device2 = create_smart_home_device("Fan", "Fan", 0);
    smart_home_device *device3 = create_smart_home_device("TV", "TV", 0);

    // Add the three smart home devices to the smart home.
    add_smart_home_device(home, device1);
    add_smart_home_device(home, device2);
    add_smart_home_device(home, device3);

    // Print the details of the smart home.
    print_smart_home(home);

    // Turn on all of the smart home devices in the smart home.
    turn_on_all_smart_home_devices(home);

    // Print the details of the smart home.
    print_smart_home(home);

    // Turn off all of the smart home devices in the smart home.
    turn_off_all_smart_home_devices(home);

    // Print the details of the smart home.
    print_smart_home(home);

    // Toggle the state of all of the smart home devices in the smart home.
    toggle_all_smart_home_devices(home);

    // Print the details of the smart home.
    print_smart_home(home);

    // Free the memory allocated for the smart home and the smart home devices.
    free(home->name);
    free(home->devices);
    free(home);
    free(device1->name);
    free(device1->type);
    free(device1);
    free(device2->name);
    free(device2->type);
    free(device2);
    free(device3->name);
    free(device3->type);
    free(device3);

    return 0;
}