//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Define the maximum number of access points that we want to scan for
#define MAX_APS 10

// Define the structure that will store the information about each access point
typedef struct {
    char ssid[32];
    int channel;
    int signal_strength;
} access_point_t;

// Define the function that will scan for access points
int scan_for_access_points(access_point_t *aps, int max_aps) {
    // Open the file that contains the list of access points
    FILE *fp = fopen("/proc/net/wireless", "r");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }

    // Read the header line
    char line[1024];
    if (fgets(line, sizeof(line), fp) == NULL) {
        perror("fgets");
        fclose(fp);
        return -1;
    }

    // Read the data lines
    int num_aps = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Parse the data line
        char *fields[8];
        int num_fields = 0;
        char *field = strtok(line, " ");
        while (field != NULL) {
            fields[num_fields++] = field;
            field = strtok(NULL, " ");
        }

        // Check if the data line contains the information about an access point
        if (num_fields >= 8 && strcmp(fields[0], "wlan0") == 0) {
            // Store the information about the access point in the array of access points
            strcpy(aps[num_aps].ssid, fields[4]);
            aps[num_aps].channel = atoi(fields[6]);
            aps[num_aps].signal_strength = atoi(fields[7]);
            num_aps++;
        }
    }

    // Close the file
    fclose(fp);

    // Return the number of access points that were found
    return num_aps;
}

// Define the function that will print the information about the access points
void print_access_points(access_point_t *aps, int num_aps) {
    // Print the header
    printf("SSID\t\tChannel\tSignal Strength\n");

    // Print the data
    for (int i = 0; i < num_aps; i++) {
        printf("%s\t\t%d\t\t%d\n", aps[i].ssid, aps[i].channel, aps[i].signal_strength);
    }
}

// Define the main function
int main(int argc, char *argv[]) {
    // Define the array of access points
    access_point_t aps[MAX_APS];

    // Scan for access points
    int num_aps = scan_for_access_points(aps, MAX_APS);
    if (num_aps == -1) {
        return EXIT_FAILURE;
    }

    // Print the information about the access points
    print_access_points(aps, num_aps);

    return EXIT_SUCCESS;
}