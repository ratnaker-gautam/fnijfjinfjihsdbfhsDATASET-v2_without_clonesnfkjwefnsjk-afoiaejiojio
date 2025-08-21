//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_APS 50
#define BUFFER_SIZE 256

typedef struct {
    char ssid[BUFFER_SIZE];
    int signal_strength;
} AccessPoint;

void execute_command(const char* command, char* output, size_t size) {
    FILE* pipe = popen(command, "r");
    if (pipe == NULL) {
        perror("popen failed");
        exit(EXIT_FAILURE);
    }

    if (fgets(output, size, pipe) == NULL) {
        perror("fgets failed");
        pclose(pipe);
        exit(EXIT_FAILURE);
    }

    pclose(pipe);
}

void parse_output(const char* output, AccessPoint* aps, int* count) {
    char* line = strtok((char*)output, "\n");
    while (line != NULL && *count < MAX_APS) {
        if (strstr(line, "ESSID:") != NULL) {
            AccessPoint ap = {0};
            sscanf(line, " ESSID:\"%[^\"]\"", ap.ssid);

            line = strtok(NULL, "\n");
            if (line != NULL && strstr(line, "Signal level=") != NULL) {
                sscanf(line, " Signal level=%d", &ap.signal_strength);
                aps[(*count)++] = ap;
            }
        }
        line = strtok(NULL, "\n");
    }
}

void display_strongest_ap(AccessPoint* aps, int count) {
    if (count == 0) {
        printf("No access points found.\n");
        return;
    }

    int strongest_index = 0;
    for (int i = 1; i < count; i++) {
        if (aps[i].signal_strength > aps[strongest_index].signal_strength) {
            strongest_index = i;
        }
    }

    printf("Strongest Access Point:\n");
    printf("SSID: %s\n", aps[strongest_index].ssid);
    printf("Signal Strength: %d dBm\n", aps[strongest_index].signal_strength);
}

int main() {
    AccessPoint aps[MAX_APS] = {0};
    int count = 0;

    char command[BUFFER_SIZE] = "iwlist scan 2>/dev/null | grep -E 'ESSID|Signal level'"; 
    char output[BUFFER_SIZE * 10] = {0};

    execute_command(command, output, sizeof(output));
    
    parse_output(output, aps, &count);
    display_strongest_ap(aps, count);

    return 0;
}