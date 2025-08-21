//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <ctype.h>

#define MAX_NETWORKS 50
#define SSID_LENGTH 32

typedef struct {
    char ssid[SSID_LENGTH];
    int signal_strength;
} WiFiNetwork;

void trim_newline(char *str) {
    char *pos;
    if ((pos = strchr(str, '\n')) != NULL) {
        *pos = '\0';
    }
}

void execute_command(const char* cmd, FILE* output_file) {
    FILE* fp;
    char buffer[256];
    
    if ((fp = popen(cmd, "r")) == NULL) {
        fprintf(stderr, "Failed to run command: %s\n", cmd);
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        fprintf(output_file, "%s", buffer);
    }

    pclose(fp);
}

void parse_networks(FILE* output_file, WiFiNetwork* networks, int* count) {
    char line[256];
    *count = 0;

    while (fgets(line, sizeof(line), output_file) != NULL) {
        if (strstr(line, "ESSID:") != NULL) {
            char *ssid_start = strstr(line, "\"") + 1;
            char *ssid_end = strstr(ssid_start, "\"");
            if (ssid_end == NULL) continue;

            int length = ssid_end - ssid_start;
            if (length >= SSID_LENGTH) {
                length = SSID_LENGTH - 1;
            }

            strncpy(networks[*count].ssid, ssid_start, length);
            networks[*count].ssid[length] = '\0';

            // Simulate signal strength extraction (for illustration)
            fscanf(output_file, "Signal level=%d", &networks[*count].signal_strength);
            (*count)++;
        }
    }
}

void display_networks(WiFiNetwork* networks, int count) {
    printf("Available Networks:\n");
    printf("-------------------\n");
    for (int i = 0; i < count; i++) {
        printf("SSID: %-30s Signal Strength: %d dBm\n", networks[i].ssid, networks[i].signal_strength);
    }
}

int main() {
    WiFiNetwork networks[MAX_NETWORKS];
    int network_count;

    // Execute the command and get the output
    FILE* output_file = tmpfile();
    if (output_file == NULL) {
        perror("Unable to create temporary file");
        return 1;
    }

    execute_command("sudo iwlist scan", output_file);
    rewind(output_file);
    parse_networks(output_file, networks, &network_count);

    fclose(output_file);
    display_networks(networks, network_count);

    return 0;
}