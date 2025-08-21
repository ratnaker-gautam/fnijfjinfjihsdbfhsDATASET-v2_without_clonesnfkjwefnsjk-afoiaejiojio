//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define MAX_PACKET_SIZE 4096
#define MAX_LOG_SIZE 1024
#define BLACKLIST_SIZE 10

// Intrusion Detection System (IDS) Structure
typedef struct {
    char ip[INET_ADDRSTRLEN];
} Blacklist;

// Function to log intrusion attempts
void log_intrusion(const char *message) {
    FILE *logfile;
    
    // Open or create the log file
    logfile = fopen("intrusion_log.txt", "a");
    if (logfile == NULL) {
        perror("Unable to open log file");
        exit(EXIT_FAILURE);
    }
    
    fprintf(logfile, "%s\n", message);
    fclose(logfile);
}

// Function to check if an IP is blacklisted
int is_blacklisted(const char *ip, Blacklist *blacklist, int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(ip, blacklist[i].ip) == 0) {
            return 1; // IP is blacklisted
        }
    }
    return 0; // IP is not blacklisted
}

// Function to simulate packet sniffing (in a real-world application, you would use a library)
void packet_sniffer(Blacklist *blacklist, int blacklist_count) {
    // Simulated packets for demonstration purposes
    const char *packets[] = {
        "192.168.1.10: GET /secret", 
        "192.168.1.20: POST /login", 
        "10.0.0.5: GET /index", 
        "192.168.1.25: GET /admin", 
        "192.168.1.10: GET /public"
    };
    
    const int packet_count = sizeof(packets) / sizeof(packets[0]);
    
    for (int i = 0; i < packet_count; i++) {
        char *packet = packets[i];
        char ip[INET_ADDRSTRLEN];
        
        // Extracting IP address from the packet
        sscanf(packet, "%[^:]", ip);
        
        // Log the project and check for blacklisted IP
        if (is_blacklisted(ip, blacklist, blacklist_count)) {
            char log_message[MAX_LOG_SIZE];
            snprintf(log_message, sizeof(log_message), "Intrusion detected from IP: %s", ip);
            log_intrusion(log_message);
        } else {
            printf("Packet from IP: %s is safe\n", ip);
        }
    }
}

// A function to initialize the blacklist
void initialize_blacklist(Blacklist *blacklist) {
    const char *banned_ips[] = {
        "192.168.1.10", 
        "192.168.1.25", 
        "10.0.0.5"
    };
    
    for (int i = 0; i < BLACKLIST_SIZE; i++) {
        if (i < (sizeof(banned_ips) / sizeof(banned_ips[0]))) {
            strncpy(blacklist[i].ip, banned_ips[i], INET_ADDRSTRLEN);
        } else {
            blacklist[i].ip[0] = '\0'; // Empty entry for unused slots
        }
    }
}

// Main function to run the IDS program
int main() {
    Blacklist blacklist[BLACKLIST_SIZE];
    
    // Initialize the blacklist
    initialize_blacklist(blacklist);
    
    printf("Intrusion Detection System Initialized.\n");
    
    // Start packet sniffing
    packet_sniffer(blacklist, BLACKLIST_SIZE);
    
    printf("Intrusion Detection System Finished Running.\n");
    
    return 0;
}