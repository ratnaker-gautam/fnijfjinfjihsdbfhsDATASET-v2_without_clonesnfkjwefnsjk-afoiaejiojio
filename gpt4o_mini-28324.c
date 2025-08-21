//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

void execute_command(const char *command, FILE *output_file) {
    char buffer[BUFFER_SIZE];
    FILE *cmd_output = popen(command, "r");
    if (cmd_output == NULL) {
        perror("Failed to run command");
        exit(1);
    }
    while (fgets(buffer, sizeof(buffer), cmd_output) != NULL) {
        fprintf(output_file, "%s", buffer);
    }
    pclose(cmd_output);
}

void parse_network_data(FILE *output_file) {
    char ssid[50];
    char bssid[50];
    char signal_level[10];
    int count = 0;
    
    while (fscanf(output_file, "Cell %*d - Address: %s\n"
                                "          Channel: %*d\n"
                                "          Frequency: %*s\n"
                                "          Quality= %[^/]/%*d\n"
                                "          Signal level=%s dBm\n"
                                "          Encryption key: %*s\n"
                                "          ESSID:\"%[^\"]\"\n",
                  bssid, signal_level, ssid) == 3) {
        printf("Network %d:\n", ++count);
        printf("  BSSID: %s\n", bssid);
        printf("  SSID: %s\n", ssid);
        printf("  Signal Level: %s dBm\n", signal_level);
        printf("\n");
    }
}

void scan_networks() {
    const char *interface = "wlan0"; // Change to your wireless interface
    char command[BUFFER_SIZE];
    
    sprintf(command, "iwlist %s scanning", interface);
    
    FILE *output_file = tmpfile();
    if (!output_file) {
        perror("Could not create temporary file");
        exit(1);
    }
    
    execute_command(command, output_file);
    rewind(output_file);
    
    parse_network_data(output_file);
    
    fclose(output_file);
}

int main() {
    printf("Wireless Network Scanner\n");
    printf("========================\n");
    scan_networks();
    printf("Scan complete.\n");
    return 0;
}