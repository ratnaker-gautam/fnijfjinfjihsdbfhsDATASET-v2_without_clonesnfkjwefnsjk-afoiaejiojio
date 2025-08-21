//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define TRUE 1
#define FALSE 0

typedef struct {
    char name[50];
    char status;
} device;

int main() {
    int num_devices;
    printf("Enter the number of devices: ");
    scanf("%d", &num_devices);

    device devices[num_devices];

    for (int i = 0; i < num_devices; i++) {
        printf("Enter device name: ");
        scanf("%s", devices[i].name);
        devices[i].status = FALSE;
    }

    while (TRUE) {
        printf("\nSmart Home Automation System\n");
        printf("1. Turn on a device\n");
        printf("2. Turn off a device\n");
        printf("3. Check device status\n");
        printf("4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter device name: ");
                scanf("%s", devices[0].name);
                for (int i = 0; i < num_devices; i++) {
                    if (strcmp(devices[i].name, devices[0].name) == 0) {
                        devices[i].status = TRUE;
                        printf("%s turned on\n", devices[i].name);
                    }
                }
                break;
            case 2:
                printf("Enter device name: ");
                scanf("%s", devices[0].name);
                for (int i = 0; i < num_devices; i++) {
                    if (strcmp(devices[i].name, devices[0].name) == 0) {
                        devices[i].status = FALSE;
                        printf("%s turned off\n", devices[i].name);
                    }
                }
                break;
            case 3:
                printf("Device status:\n");
                for (int i = 0; i < num_devices; i++) {
                    printf("%s: %s\n", devices[i].name, devices[i].status == TRUE? "On" : "Off");
                }
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}