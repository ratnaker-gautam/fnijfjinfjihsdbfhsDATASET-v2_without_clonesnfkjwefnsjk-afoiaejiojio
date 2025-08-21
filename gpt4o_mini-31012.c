//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256
#define MAX_APS 10

typedef struct {
    char ssid[32];
    int signal_strength;
} AccessPoint;

// Function to execute a shell command and retrieve its output
void execute_command(const char *cmd, char *output, size_t size) {
    FILE *fp;
    if ((fp = popen(cmd, "r")) == NULL) {
        perror("popen failed");
        return;
    }
    
    if (fgets(output, size, fp) == NULL) {
        perror("fgets failed");
    }
    
    pclose(fp);
}

// Function to parse the signal strength from iwconfig output
void parse_signal_strength(const char *output, AccessPoint *ap) {
    char *line = strtok((char *)output, "\n");
    while (line != NULL) {
        if (strstr(line, "SSID") != NULL) {
            sscanf(line, "ESSID:\"%[^\"]\"", ap->ssid);
        } else if (strstr(line, "Signal level") != NULL) {
            sscanf(line, "Signal level=%d", &ap->signal_strength);
        }
        line = strtok(NULL, "\n");
    }
}

// Function to display access points
void display_access_points(AccessPoint *aps, int count) {
    printf("\nDetected Wi-Fi Access Points:\n");
    printf("-----------------------------------\n");
    printf("%-30s %-15s\n", "SSID", "Signal Strength (dBm)");
    printf("-----------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-30s %-15d\n", aps[i].ssid, aps[i].signal_strength);
    }
    printf("-----------------------------------\n");
}

int main() {
    char command[] = "iwconfig 2>/dev/null";
    char output[BUFFER_SIZE * MAX_APS];

    // Execute the command and get output
    execute_command(command, output, sizeof(output));
    
    AccessPoint aps[MAX_APS];
    int ap_count = 0;

    // Tokenize output to split multiple access points
    char *ap_token = strtok(output, "\n\n");
    
    // Loop through each found access point
    while (ap_token != NULL && ap_count < MAX_APS) {
        parse_signal_strength(ap_token, &aps[ap_count]);
        ap_count++;
        ap_token = strtok(NULL, "\n\n");
    }

    // Display the accessed Wi-Fi Signal Strength
    display_access_points(aps, ap_count);
    
    return 0;
}