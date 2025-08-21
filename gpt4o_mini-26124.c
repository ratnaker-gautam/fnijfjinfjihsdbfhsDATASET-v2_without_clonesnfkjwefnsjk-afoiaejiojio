//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <time.h>

// A grim structure to hold packet information in our new world
struct PacketInfo {
    struct pcap_pkthdr header;
    const u_char *data;
};

// Function declarations
void packet_handler(u_char *user_data, const struct pcap_pkthdr *pkthdr, const u_char *packet);
void log_packet_info(const struct PacketInfo *pkt);
void print_time(uint32_t timestamp);

// Main function for packet monitoring
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <network_interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *dev = argv[1];  // Network interface to monitor
    char errbuf[PCAP_ERRBUF_SIZE];

    // Opening the interface for packet capture
    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (!handle) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    fprintf(stdout, "Commencing packet monitoring on %s...\n", dev);
    
    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);
    
    // Clean up
    pcap_close(handle);
    return EXIT_SUCCESS;
}

// Callback function that processes each packet
void packet_handler(u_char *user_data, const struct pcap_pkthdr *pkthdr, const u_char *packet) {
    struct PacketInfo pkt;
    pkt.header = *pkthdr;
    pkt.data = packet;

    log_packet_info(&pkt);  // Log the packet information
}

// Function to log packet information
void log_packet_info(const struct PacketInfo *pkt) {
    printf("Packet captured at: ");
    print_time(pkt->header.ts.tv_sec);
    printf("Length: %d bytes\n", pkt->header.len);
    
    // You may want to expand logging for raw packet data or protocol info.
    printf("Data (first 16 bytes): ");
    for (int i = 0; i < 16 && i < pkt->header.len; i++) {
        printf("%02x ", pkt->data[i]);
    }
    printf("\n-------------------------------------\n");
}

// Function to display the time in a post-apocalyptic manner
void print_time(uint32_t timestamp) {
    time_t t = (time_t)timestamp;
    struct tm *tm_info = localtime(&t);
    
    // Display time in a ruined format
    char buffer[80];
    strftime(buffer, 80, "%Y-%m-%d %H:%M:%S", tm_info);
    printf("%s (In a world of chaos)\n", buffer);
}

// Compilation command: gcc -o post_apoc_monitor post_apoc_monitor.c -lpcap