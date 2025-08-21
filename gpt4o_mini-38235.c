//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#define MAX_APS 100
#define BUFFER_SIZE 256

typedef struct {
    char ssid[32];
    int strength; // Signal strength in dBm
} AccessPoint;

void execute_command(const char *command, char *output, size_t output_size) {
    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(EXIT_FAILURE);
    }

    fgets(output, output_size, fp);
    pclose(fp);
}

void parse_output(char *output, AccessPoint *ap_list, int *count) {
    char *line = strtok(output, "\n");
    while (line != NULL && *count < MAX_APS) {
        if (sscanf(line, "%31s %d", ap_list[*count].ssid, &ap_list[*count].strength) == 2) {
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void display_signal_strengths(AccessPoint *ap_list, int count) {
    printf("\nWi-Fi Signal Strength Analyzer\n");
    printf("-------------------------------\n");
    printf("%-32s | %s\n", "SSID", "Signal Strength (dBm)");
    printf("-------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-32s | %d\n", ap_list[i].ssid, ap_list[i].strength);
    }
    printf("-------------------------------\n");
}

void sort_access_points(AccessPoint *ap_list, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (ap_list[j].strength < ap_list[j + 1].strength) {
                AccessPoint temp = ap_list[j];
                ap_list[j] = ap_list[j + 1];
                ap_list[j + 1] = temp;
            }
        }
    }
}

void analyze_signal() {
    AccessPoint ap_list[MAX_APS];
    char command_output[BUFFER_SIZE];
    int ap_count = 0;

    execute_command("nmcli -f SSID,SIGNAL dev wifi", command_output, sizeof(command_output));
    parse_output(command_output, ap_list, &ap_count);
    sort_access_points(ap_list, ap_count);
    display_signal_strengths(ap_list, ap_count);
}

int main() {
    while (1) {
        analyze_signal();
        printf("Analyzing again in 5 seconds...\n\n");
        sleep(5);
    }

    return 0;
}