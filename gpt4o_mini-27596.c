//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_AP 50
#define MAX_SSID_LENGTH 32
#define BUFFER_SIZE 256

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength;
} AccessPoint;

AccessPoint access_points[MAX_AP];
int ap_count = 0;

void clear_access_points() {
    for(int i = 0; i < MAX_AP; i++) {
        memset(access_points[i].ssid, 0, MAX_SSID_LENGTH);
        access_points[i].signal_strength = 0;
    }
    ap_count = 0;
}

int parse_output(char *buf) {
    char *ssid;
    int signal_strength;
    char *token;

    // Look for SSID and Signal quality in raw output
    if ((token = strtok(buf, "\n")) != NULL) {
        while (token != NULL && ap_count < MAX_AP) {
            if (strstr(token, "SSID:") != NULL) {
                ssid = strtok(token + 6, "\n");
                if (ssid != NULL) {
                    strncpy(access_points[ap_count].ssid, ssid, MAX_SSID_LENGTH - 1);
                }
            }
            if (strstr(token, "Signal:") != NULL) {
                signal_strength = atoi(token + 8);
                access_points[ap_count].signal_strength = signal_strength;
                ap_count++;
            }
            token = strtok(NULL, "\n");
        }
    }
    return ap_count;
}

void display_access_points() {
    printf("\nAccess Points Detected:\n");
    printf("%-32s | Signal Strength\n", "SSID");
    printf("-------------------------------------\n");
    for (int i = 0; i < ap_count; i++) {
        printf("%-32s | %d dBm\n", access_points[i].ssid, access_points[i].signal_strength);
    }
    printf("-------------------------------------\n");
}

void execute_command(const char *command) {
    FILE *fp;
    char buffer[BUFFER_SIZE];

    // Execute the command and read the output
    if ((fp = popen(command, "r")) == NULL) {
        perror("popen failed");
        exit(EXIT_FAILURE);
    }

    clear_access_points();
    while (fgets(buffer, sizeof(buffer) - 1, fp) != NULL) {
        parse_output(buffer);
    }

    pclose(fp);
}

void analyze_signal_strength() {
    const char *command = "nmcli -f ssid,signal dev wifi";
    execute_command(command);

    display_access_points();
}

int main() {
    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("===============================\n");

    analyze_signal_strength();

    return 0;
}