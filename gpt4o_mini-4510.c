//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_PACKETS 1024
#define SIGNATURES_COUNT 3

// Structure to hold a suspicious signature
typedef struct {
    char *pattern;
    char *description;
} Signature;

// Array of suspicious signatures
Signature signatures[SIGNATURES_COUNT] = {
    {"malicious_pattern_1", "Potential malware activity detected."},
    {"unusual_login", "Unusual login attempt detected."},
    {"network_scan", "Possible network scanning activity."}
};

// Callback function to process captured packets
void packet_handler(u_char *user, const struct pcap_pkthdr *pkthdr, const u_char *packet) {
    const char *payload = (const char *)(packet + 14); // Skip Ethernet header
    for (int i = 0; i < SIGNATURES_COUNT; i++) {
        if (strstr(payload, signatures[i].pattern) != NULL) {
            printf("ALERT: %s\n", signatures[i].description);
        }
    }
}

// Function to initialize packet capturing
void start_packet_capture(const char *device) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the device for capturing
    handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        return;
    }

    // Start capturing packets
    pcap_loop(handle, MAX_PACKETS, packet_handler, NULL);

    // Close the pcap handle
    pcap_close(handle);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <network_device>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    printf("Starting intrusion detection system on device: %s\n", argv[1]);
    
    start_packet_capture(argv[1]);

    return 0;
}