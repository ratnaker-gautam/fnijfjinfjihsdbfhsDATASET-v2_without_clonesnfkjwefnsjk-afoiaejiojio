//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_LINE_LENGTH 256
#define WIFI_INFO_COMMAND "nmcli -f SSID,SIGNAL device wifi"

void execute_command(const char *command, char output[MAX_LINE_LENGTH]) {
    FILE *fp;
    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    fgets(output, MAX_LINE_LENGTH, fp);
    pclose(fp);
}

void parse_wifi_info(char *result) {
    char *line = strtok(result, "\n");
    printf("%-30s | %s\n", "SSID", "Signal Strength (%)");
    printf("-------------------------------------------\n");

    while (line != NULL) {
        char *ssid = strtok(line, ":");
        char *signal = strtok(NULL, ":");
        if (ssid && signal) {
            printf("%-30s | %s\n", ssid, signal);
        }
        line = strtok(NULL, "\n");
    }
}

void clear_screen() {
    printf("\033[H\033[J");
}

int main() {
    char output[MAX_LINE_LENGTH * 5];
    char *wifi_info_command = WIFI_INFO_COMMAND;
    
    while (1) {
        clear_screen();
        execute_command(wifi_info_command, output);
        parse_wifi_info(output);
        
        printf("\nPress Ctrl+C to exit...\n");
        sleep(5); // Refresh every 5 seconds
    }

    return 0;
}