//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <errno.h>
#include <getopt.h>

#define MAX_AP 100
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[32];
    int signal_strength;
} AccessPoint;

void print_usage() {
    printf("Usage: wifi_analyzer -i <interface>\n");
    printf("   -i, --interface    Network interface to scan (e.g., wlan0)\n");
    printf("   -h, --help         Display this help message\n");
}

int parse_arguments(int argc, char *argv[], char *interface) {
    int opt;
    while ((opt = getopt(argc, argv, "i:h")) != -1) {
        switch (opt) {
        case 'i':
            strncpy(interface, optarg, 31);
            interface[31] = '\0'; // Ensure null termination
            break;
        case 'h':
            print_usage();
            exit(0);
        default:
            print_usage();
            exit(EXIT_FAILURE);
        }
    }
    return 0;
}

void scan_wifi(const char *interface, AccessPoint *aps, int *num_aps) {
    char command[BUFFER_SIZE];
    FILE *fp;

    snprintf(command, sizeof(command), "nmcli -f SSID,SIGNAL dev wifi list --rescan yes | grep -v '^--'");

    if ((fp = popen(command, "r")) == NULL) {
        perror("Failed to run command");
        exit(EXIT_FAILURE);
    }

    *num_aps = 0;
    while (fgets(command, sizeof(command) - 1, fp) != NULL && *num_aps < MAX_AP) {
        sscanf(command, "%31s %d", aps[*num_aps].ssid, &aps[*num_aps].signal_strength);
        (*num_aps)++;
    }

    pclose(fp);
}

void sort_access_points(AccessPoint *aps, int num_aps) {
    for (int i = 0; i < num_aps - 1; i++) {
        for (int j = i + 1; j < num_aps; j++) {
            if (aps[i].signal_strength < aps[j].signal_strength) {
                AccessPoint temp = aps[i];
                aps[i] = aps[j];
                aps[j] = temp;
            }
        }
    }
}

void display_signal_strength(AccessPoint *aps, int num_aps) {
    printf("\nAccess Points Signal Strength:\n");
    printf("%-32s %s\n", "SSID", "Signal Strength (%)");
    printf("-----------------------------------------\n");
    for (int i = 0; i < num_aps; i++) {
        printf("%-32s %d\n", aps[i].ssid, aps[i].signal_strength);
    }
}

int main(int argc, char *argv[]) {
    char interface[32] = "wlan0";
    AccessPoint aps[MAX_AP];
    int num_aps = 0;

    parse_arguments(argc, argv, interface);
    scan_wifi(interface, aps, &num_aps);
    sort_access_points(aps, num_aps);
    display_signal_strength(aps, num_aps);

    return 0;
}