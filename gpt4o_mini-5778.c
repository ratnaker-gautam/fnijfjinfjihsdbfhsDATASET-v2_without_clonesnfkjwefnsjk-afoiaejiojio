//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_APS 100
#define BUFFER_SIZE 256
#define COMMAND "nmcli -t -f ssid,dBm dev wifi | sort -t: -k2 -n"

typedef struct {
    char ssid[BUFFER_SIZE];
    int signal_strength;
} AccessPoint;

AccessPoint aps[MAX_APS];
int ap_count = 0;

void handle_signal(int signal) {
    if (signal == SIGINT) {
        printf("\nSignal strength analysis interrupted. Exiting gracefully...\n");
        exit(0);
    }
}

void analyze_signal_strength(const char *wifi_data) {
    char *line;
    char data_copy[BUFFER_SIZE];
    strcpy(data_copy, wifi_data);
    
    line = strtok(data_copy, "\n");
    while (line != NULL && ap_count < MAX_APS) {
        sscanf(line, "%[^:]:%d", aps[ap_count].ssid, &aps[ap_count].signal_strength);
        ap_count++;
        line = strtok(NULL, "\n");
    }
    printf("\nAccess Points found: %d\n", ap_count);
}

void display_results() {
    printf("\nSSID                             Signal Strength (dBm)\n");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < ap_count; i++) {
        printf("%-30s %d\n", aps[i].ssid, aps[i].signal_strength);
    }
    printf("----------------------------------------------------\n");
}

void run_analysis() {

    FILE *pipe = popen(COMMAND, "r");
    if (pipe == NULL) {
        perror("Failed to run command");
        exit(EXIT_FAILURE);
    }

    char wifi_data[BUFFER_SIZE * MAX_APS] = "";
    while (fgets(wifi_data + strlen(wifi_data), sizeof(wifi_data) - strlen(wifi_data), pipe) != NULL);
    pclose(pipe);

    analyze_signal_strength(wifi_data);
    display_results();
}

void sort_access_points() {
    for (int i = 0; i < ap_count - 1; i++) {
        for (int j = 0; j < ap_count - i - 1; j++) {
            if (aps[j].signal_strength < aps[j + 1].signal_strength) {
                AccessPoint temp = aps[j];
                aps[j] = aps[j + 1];
                aps[j + 1] = temp;
            }
        }
    }
}

int main(void) {
    signal(SIGINT, handle_signal);

    while (1) {
        printf("Running Wi-Fi Signal Strength Analyzer...\n");
        run_analysis();
        sort_access_points();

        char option;
        printf("\nWould you like to run the analysis again? (y/n): ");
        scanf(" %c", &option);
        if (option != 'y' && option != 'Y') {
            break;
        }
        
        memset(aps, 0, sizeof(aps));
        ap_count = 0;
        sleep(2);
    }

    printf("Exiting Wi-Fi Signal Strength Analyzer... Goodbye!\n");
    return 0;
}