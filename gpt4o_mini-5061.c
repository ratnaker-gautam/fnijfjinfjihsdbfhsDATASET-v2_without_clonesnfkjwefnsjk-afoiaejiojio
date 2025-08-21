//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define COMMAND_BUFFER_SIZE 128
#define ALERT_THRESHOLD -60

void warn_if_weak_signal(int signal_strength) {
    if (signal_strength < ALERT_THRESHOLD) {
        fprintf(stderr, "WARNING: Signal strength is dangerously low! (%d dBm)\n", signal_strength);
    }
}

void log_signal_strength(int signal_strength) {
    FILE *log_file = fopen("wifi_signal_log.txt", "a");
    if (log_file == NULL) {
        fprintf(stderr, "ERROR: Unable to open log file!\n");
        exit(EXIT_FAILURE);
    }
    fprintf(log_file, "Signal strength: %d dBm, Timestamp: %ld\n", signal_strength, time(NULL));
    fclose(log_file);
}

int get_signal_strength() {
    FILE *fp;
    char command[COMMAND_BUFFER_SIZE];
    char response[COMMAND_BUFFER_SIZE];
    
    snprintf(command, sizeof(command), "nmcli -f IN-USE,SIGNAL dev wifi | grep '*' | awk '{print $2}'");
    
    if ((fp = popen(command, "r")) == NULL) {
        fprintf(stderr, "ERROR: Could not run command to get signal strength!\n");
        exit(EXIT_FAILURE);
    }
    
    if (fgets(response, sizeof(response), fp) != NULL) {
        pclose(fp);
        return atoi(response);
    } else {
        pclose(fp);
        fprintf(stderr, "ERROR: Unable to fetch Wi-Fi signal strength!\n");
        exit(EXIT_FAILURE);
    }
}

void check_wifi_status() {
    while (1) {
        int signal_strength = get_signal_strength();
        
        printf("Current Wi-Fi Signal Strength: %d dBm\n", signal_strength);
        log_signal_strength(signal_strength);
        warn_if_weak_signal(signal_strength);
        
        // Sleep for 5 seconds - a slight pause to prevent overloading the system
        sleep(5);
    }
}

int main(int argc, char *argv[]) {
    printf("Wi-Fi Signal Strength Analyzer: Running with vigilance...\n");
    
    // Initiate the monitoring process
    check_wifi_status();
    
    return 0;
}