//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PACKETS 100
#define MAX_PACKET_SIZE 256
#define SUSPICIOUS_PATTERNS 5

const char* patterns[SUSPICIOUS_PATTERNS] = {
    "hack",
    "attack",
    "bypass",
    "malware",
    "exploit"
};

void log_intrusion(const char *packet) {
    FILE *log_file = fopen("intrusion_log.txt", "a");
    if (log_file != NULL) {
        time_t now = time(NULL);
        fprintf(log_file, "Potential Intrusion Detected! Packet: '%s' at %s", 
                packet, ctime(&now));
        fclose(log_file);
    } else {
        printf("Error opening log file!\n");
    }
}

int is_suspicious(const char *packet) {
    for (int i = 0; i < SUSPICIOUS_PATTERNS; i++) {
        if (strstr(packet, patterns[i]) != NULL) {
            return 1; // indicates a suspicious packet
        }
    }
    return 0; // not suspicious
}

void analyze_packet(const char *packet) {
    if (is_suspicious(packet)) {
        printf("Alert: Suspicious packet detected: '%s'\n", packet);
        log_intrusion(packet);
    } else {
        printf("Packet is normal: '%s'\n", packet);
    }
}

void simulate_network_traffic() {
    const char *test_packets[MAX_PACKETS] = {
        "GET /index.html", 
        "POST /login", 
        "GET /info",
        "hack attempt detected",
        "bypass firewall",
        "malware found in download",
        "normal traffic",
        "attack on server",
        "exploit vulnerability",
        "GET /about"
    };
    
    srand(time(NULL));
    printf("Simulating network traffic...\n");
    
    for (int i = 0; i < MAX_PACKETS; i++) {
        const char *packet = test_packets[rand() % (sizeof(test_packets) / sizeof(test_packets[0]))];
        analyze_packet(packet);
    }
}

int main() {
    printf("********** Intrusion Detection System **********\n");
    simulate_network_traffic();
    printf("***********************************************\n");
    return 0;
}