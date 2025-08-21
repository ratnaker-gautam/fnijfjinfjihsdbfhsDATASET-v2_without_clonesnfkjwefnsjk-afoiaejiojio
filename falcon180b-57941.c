//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIFI_NETWORKS 10
#define MAX_SSID_LENGTH 32

#define WIFI_SIGNAL_STRENGTH_OFFSET 100
#define WIFI_SIGNAL_STRENGTH_MULTIPLIER 2

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength;
} wifi_network_t;

int main() {
    wifi_network_t networks[MAX_WIFI_NETWORKS];
    int num_networks = 0;

    char input_buffer[1024];
    while (fgets(input_buffer, sizeof(input_buffer), stdin)!= NULL) {
        char *line = strtok(input_buffer, "\n");

        while (line!= NULL) {
            if (num_networks >= MAX_WIFI_NETWORKS) {
                printf("Error: Maximum number of WiFi networks reached.\n");
                break;
            }

            char *ssid_start = strstr(line, "SSID:");
            if (ssid_start == NULL) {
                line = strtok(NULL, " ");
                continue;
            }

            char *ssid_end = strstr(ssid_start, "\"");
            if (ssid_end == NULL) {
                line = strtok(NULL, " ");
                continue;
            }

            int ssid_length = ssid_end - ssid_start - 5; // -5 for "SSID:" and "\"
            if (ssid_length > MAX_SSID_LENGTH) {
                printf("Error: SSID too long.\n");
                break;
            }

            strncpy(networks[num_networks].ssid, ssid_start + 5, ssid_length);
            networks[num_networks].ssid[ssid_length] = '\0';
            networks[num_networks].signal_strength = 0;

            line = strtok(NULL, " ");
        }

        num_networks++;
    }

    printf("WiFi Signal Strength Analyzer Results:\n");
    for (int i = 0; i < num_networks; i++) {
        printf("%s (%d%%): ", networks[i].ssid, networks[i].signal_strength);

        for (int j = 0; j < networks[i].signal_strength / WIFI_SIGNAL_STRENGTH_OFFSET; j++) {
            printf("*");
        }

        for (int j = networks[i].signal_strength / WIFI_SIGNAL_STRENGTH_OFFSET; j < 5; j++) {
            printf(" ");
        }

        printf("\n");
    }

    return 0;
}