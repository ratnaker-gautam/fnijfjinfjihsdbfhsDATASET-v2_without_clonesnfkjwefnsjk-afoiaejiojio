//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <linux/wireless.h>
#include <netinet/in.h>
#include <netdb.h>
#include <errno.h>

// Cyberpunk libraries for aesthetics
#include <time.h>

#define MAX_SSID_LEN 32
#define MAX_APS 20

typedef struct {
    char ssid[MAX_SSID_LEN];
    int signal_strength;
} WiFiNetwork;

void set_color(const char *color) {
    printf("\033[%sm", color);
}

void reset_color() {
    printf("\033[0m");
}

void print_border() {
    set_color("36"); // Cyan color
    printf("=========================================\n");
    reset_color();
}

void print_header() {
    set_color("35"); // Magenta color
    print_border();
    printf("           Wi-Fi Signal Strength          \n");
    print_border();
    reset_color();
}

int scan_wifi(WiFiNetwork networks[MAX_APS]) {
    FILE *fp;
    char path[1035];
    char command[50];
    snprintf(command, sizeof(command), "nmcli -t -f ssid,signal dev wifi");

    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        return -1;
    }

    int count = 0;
    while (fgets(path, sizeof(path), fp) != NULL) {
        char *token = strtok(path, ":");
        if (token != NULL) {
            strncpy(networks[count].ssid, token, MAX_SSID_LEN);
            token = strtok(NULL, ":");
            if (token != NULL) {
                networks[count].signal_strength = atoi(token);
                count++;
            }
        }
    }
    pclose(fp);
    return count;
}

void sort_networks(WiFiNetwork networks[MAX_APS], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (networks[j].signal_strength < networks[j + 1].signal_strength) {
                WiFiNetwork temp = networks[j];
                networks[j] = networks[j + 1];
                networks[j + 1] = temp;
            }
        }
    }
}

void display_networks(WiFiNetwork networks[MAX_APS], int count) {
    for (int i = 0; i < count; i++) {
        set_color("32"); // Green color
        printf("[%2d] ", i + 1);
        reset_color();
        printf("%-30s Signal: %3d dBm\n", networks[i].ssid, networks[i].signal_strength);
    }
}

void simulate_cyberpunk_aesthetics() {
    char *messages[] = {
        "Linking to the grid...",
        "Signal frequencies detected...",
        "Loading matrix...",
        "Scanning for hidden networks...",
        "Decrypting signals...",
        "Establishing connections...",
    };
    srand(time(0));
    for (int i = 0; i < 6; i++) {
        printf("\r%s", messages[i]);
        usleep(750000); // Sleep for 0.75 seconds
    }
    printf("\n");
}

int main() {
    WiFiNetwork networks[MAX_APS];
    int count;

    print_header();
    simulate_cyberpunk_aesthetics();

    count = scan_wifi(networks);
    if (count < 0) {
        fprintf(stderr, "Error scanning networks\n");
        return 1;
    } else if (count == 0) {
        printf("No networks found.\n");
        return 0;
    }

    sort_networks(networks, count);
    display_networks(networks, count);

    print_border();
    set_color("34"); // Blue color
    printf("Press Ctrl+C to exit the analyzer...\n");
    reset_color();
    
    while (1) {
        pause(); // Wait for an interrupt
    }

    return 0;
}