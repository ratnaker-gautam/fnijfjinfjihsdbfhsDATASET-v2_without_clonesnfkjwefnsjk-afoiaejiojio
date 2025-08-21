//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_DEVICES 4

struct gps_device {
    char name[50];
    int latitude;
    int longitude;
};

int device_count = 0;
struct gps_device devices[MAX_DEVICES];

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_DEVICES; i++) {
        devices[i].name[0] = 'D';
        devices[i].name[1] = 'e';
        devices[i].name[2] = 'v';
        devices[i].name[3] = 'i';
        devices[i].name[4] = 'c';
        devices[i].name[5] = 'e';
        devices[i].name[6] ='s';
        devices[i].name[7] = 'i';
        devices[i].name[8] = 't';
        devices[i].name[9] = 'e';
        devices[i].name[10] ='m';
        devices[i].name[11] = 'p';
        devices[i].name[12] = 'l';
        devices[i].name[13] = 'a';
        devices[i].name[14] = 't';
        devices[i].name[15] = 'e';
        devices[i].name[16] = 'r';
        devices[i].name[17] = 'p';
        devices[i].name[18] = 'o';
        devices[i].name[19] = 't';
        devices[i].name[20] ='s';
        devices[i].name[21] = '\0';

        devices[i].latitude = rand() % 1000;
        devices[i].longitude = rand() % 1000;

        device_count++;
    }

    int n = device_count;

    char *devices_str[MAX_DEVICES];
    for (int i = 0; i < n; i++) {
        devices_str[i] = (char*)malloc(sizeof(char) * (strlen(devices[i].name) + 1));
        strcpy(devices_str[i], devices[i].name);
    }

    printf("Device Count: %d\n", n);
    printf("Devices:\n");
    for (int i = 0; i < n; i++) {
        printf("%s\n", devices_str[i]);
    }

    return 0;
}