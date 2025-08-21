//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SNAP_LEN 1518
#define SIZE_ETHERNET 14
#define ETHER_ADDR_LEN 6
#define WIFI_FRAME_TYPE 0x00
#define MAX_SSID_LEN 32

static volatile int keepRunning = 1;

void intHandler(int dummy) {
    keepRunning = 0;
}

struct wifi_frame {
    unsigned char addr1[ETHER_ADDR_LEN]; // Destination
    unsigned char addr2[ETHER_ADDR_LEN]; // Source
    unsigned char addr3[ETHER_ADDR_LEN]; // BSSID
    unsigned short frame_control; // Frame control field
    unsigned char ssid[MAX_SSID_LEN]; // SSID
    unsigned char ssid_len; // Length of SSID
};

// Initialize and capture packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    const struct wifi_frame *frame = (struct wifi_frame *)(packet + SIZE_ETHERNET);
    
    // Check if the packet is of type 0x00 (data frame) and has a valid SSID
    if (frame->frame_control == WIFI_FRAME_TYPE) {
        int ssid_len = frame->ssid_len;
        if (ssid_len > 0 && ssid_len <= MAX_SSID_LEN) {
            char ssid[MAX_SSID_LEN + 1];
            memcpy(ssid, frame->ssid, ssid_len);
            ssid[ssid_len] = '\0'; // Null-terminate SSID
            printf("Found SSID: %s\n", ssid);
        }
    }
}

int main(int argc, char *argv[]) {
    char *dev; // Device to be used
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    signal(SIGINT, intHandler); // Handle CTRL+C interrupt

    // Find a device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Could not find device: %s\n", errbuf);
        exit(EXIT_FAILURE);
    }
    
    // Open the device for packet capture
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        exit(EXIT_FAILURE);
    }

    printf("Scanning for wireless networks on device: %s\n", dev);

    while (keepRunning) {
        pcap_loop(handle, 0, packet_handler, NULL);
    }

    // Cleanup
    pcap_close(handle);
    printf("Stopped scanning and cleaned up resources.\n");
    return 0;
}