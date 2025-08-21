//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000
#define MAX_SSIDS 10

typedef struct {
    char ssid[MAX_LENGTH];
    int signal_strength;
} SSID;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Please provide a Wi-Fi scan file as an argument.\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    SSID ssids[MAX_SSIDS];
    int num_ssids = 0;

    char line[MAX_LENGTH];
    while (fgets(line, MAX_LENGTH, file)!= NULL) {
        char *ssid_start = strstr(line, "SSID:");
        if (ssid_start == NULL) {
            continue;
        }

        char *ssid_end = strstr(ssid_start, "\n");
        if (ssid_end == NULL) {
            continue;
        }

        int ssid_length = ssid_end - ssid_start;
        if (ssid_length <= 0 || ssid_length >= MAX_LENGTH) {
            continue;
        }

        strncpy(ssids[num_ssids].ssid, ssid_start + 6, ssid_length - 6);
        ssids[num_ssids].ssid[ssid_length - 6] = '\0';
        num_ssids++;

        if (num_ssids >= MAX_SSIDS) {
            break;
        }
    }

    fclose(file);

    printf("Number of SSIDs: %d\n", num_ssids);

    for (int i = 0; i < num_ssids; i++) {
        printf("SSID %d: %s\n", i + 1, ssids[i].ssid);
    }

    return 0;
}