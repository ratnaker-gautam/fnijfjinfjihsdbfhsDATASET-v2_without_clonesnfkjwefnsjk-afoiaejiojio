//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_AP 50
#define BUFFER_SIZE 256

// Structure to hold Access Point (AP) information
typedef struct {
    char ssid[BUFFER_SIZE];
    int signal_strength;
} AccessPoint;

// Function to execute system command and get output
void get_wifi_info(char *command, char *output) {
    FILE *fp;
    fp = popen(command, "r");
    if (fp == NULL) {
        printf("Failed to run command\n");
        exit(1);
    }
    
    fgets(output, BUFFER_SIZE, fp);
    pclose(fp);
}

// Function to parse the output of the iwlist command
int parse_wifi_output(char *output, AccessPoint *aps) {
    char *line = strtok(output, "\n");
    int count = 0;

    while (line != NULL) {
        if (strncmp(line, "ESSID:", 6) == 0) {
            sscanf(line + 7, "\"%[^\"]\"", aps[count].ssid);
        } else if (strstr(line, "dBm") != NULL) {
            sscanf(line, " Signal level=%d", &aps[count].signal_strength);
            count++;
        }
        line = strtok(NULL, "\n");
    }
    return count;
}

// Function to sort Access Points based on signal strength
void sort_access_points(AccessPoint *aps, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (aps[j].signal_strength < aps[j + 1].signal_strength) {
                AccessPoint temp = aps[j];
                aps[j] = aps[j + 1];
                aps[j + 1] = temp;
            }
        }
    }
}

// Function to display Access Points and their signal strength
void display_access_points(AccessPoint *aps, int count) {
    printf("\n📶 Wi-Fi Signal Strength Analyzer 📶\n");
    printf("=====================================\n");
    for (int i = 0; i < count; i++) {
        printf("📡 Access Point: %s\n", aps[i].ssid);
        printf("💪 Signal Strength: %d dBm\n", aps[i].signal_strength);
        printf("-------------------------------------\n");
    }
}

int main() {
    char command[] = "sudo iwlist scan";
    char output[BUFFER_SIZE * 20]; // Allocate enough space for output
    AccessPoint aps[MAX_AP];
    
    get_wifi_info(command, output);
    
    int ap_count = parse_wifi_output(output, aps);
    
    if (ap_count == 0) {
        printf("No Access Points found! 😢\n");
        return 0;
    }
    
    sort_access_points(aps, ap_count);
    
    display_access_points(aps, ap_count);
    
    printf("🎉 Happy networking! Enjoy your connection! 🎉\n");
    
    return 0;
}