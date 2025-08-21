//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 50
#define COMMAND_BUFFER 256

typedef struct {
    char ssid[32];
    int signal_strength; 
} Network;

void clear_buffer() {
    while (getchar() != '\n'); 
}

void fetch_networks(Network *networks, int *network_count) {
    FILE *fp;
    char command[COMMAND_BUFFER];
    char buffer[COMMAND_BUFFER];

    strcpy(command, "nmcli -f SSID,SIGNAL dev wifi");

    // Open the command for reading.
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n" );
        exit(1);
    }

    int count = 0;
    // Read the output a line at a time - output it.
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (count == 0) { // Skip header
            count++;
            continue;
        }
        sscanf(buffer, "%31s %d", networks[count - 1].ssid, &networks[count - 1].signal_strength);
        count++;
    }

    *network_count = count - 1; // excluding header
    // Close the command
    pclose(fp);
}

void print_networks(Network *networks, int network_count) {
    printf("\n\n🌐 Available Wi-Fi Networks 🌐\n");
    printf("--------------------------------\n");
    for (int i = 0; i < network_count; i++) {
        printf("SSID: %-30s | Signal Strength: %d%%\n", networks[i].ssid, networks[i].signal_strength);
    }
    printf("--------------------------------\n");
}

void analyze_signal_strength(Network *networks, int network_count) {
    int strong_count = 0, moderate_count = 0, weak_count = 0;

    for (int i = 0; i < network_count; i++) {
        if (networks[i].signal_strength >= 75) {
            strong_count++;
        } else if (networks[i].signal_strength >= 40) {
            moderate_count++;
        } else {
            weak_count++;
        }
    }

    printf("\n📊 Signal Strength Analysis 📊\n");
    printf("Strong Signals (75%%+): %d\n", strong_count);
    printf("Moderate Signals (40%% to 74%%): %d\n", moderate_count);
    printf("Weak Signals (below 40%%): %d\n", weak_count);
}

int main() {
    Network networks[MAX_NETWORKS];
    int network_count = 0;
    
    fetch_networks(networks, &network_count);
    
    print_networks(networks, network_count);
    
    analyze_signal_strength(networks, network_count);

    char again;
    printf("\nWould you like to refresh the results? (y/n): ");
    scanf(" %c", &again);
    clear_buffer();
    
    if (again == 'y' || again == 'Y') {
        main(); // Restart for fresh results
    } else {
        printf("\nThank you for using the Wi-Fi Signal Strength Analyzer! Stay connected! 💻✨\n");
    }

    return 0;
}