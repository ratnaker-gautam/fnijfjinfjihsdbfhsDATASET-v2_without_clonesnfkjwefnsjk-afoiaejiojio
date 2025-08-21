//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pcap.h>
#include <signal.h>

#define SNAP_LEN 1500
#define SIZE_ETHERNET 14
#define ETHER_TYPE 0x0800
#define WLAN_MGMT 0x00
#define WLAN_CTL 0x02
#define WLAN_DATA 0x04

struct ethernet_header {
    u_char dst_mac[6];
    u_char src_mac[6];
    u_short ether_type;
};

struct wifi_frame {
    struct ethernet_header eth_hdr;
    u_char i_fc[2];
    u_char i_dur[2];
    u_char i_addr1[6];
    u_char i_addr2[6];
    u_char i_addr3[6];
    u_short i_seq;
};

void handle_signal(int sig) {
    printf("\nCaptured terminated!\n");
    exit(0);
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct wifi_frame *wifi_frame_ptr = (struct wifi_frame *)packet;

    // Check if the frame is a management frame (beacon frame for example)
    if (wifi_frame_ptr->i_fc[0] & WLAN_MGMT) {
        printf("Detected Wireless Network:\n");
        printf("Source MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
               wifi_frame_ptr->eth_hdr.src_mac[0],
               wifi_frame_ptr->eth_hdr.src_mac[1],
               wifi_frame_ptr->eth_hdr.src_mac[2],
               wifi_frame_ptr->eth_hdr.src_mac[3],
               wifi_frame_ptr->eth_hdr.src_mac[4],
               wifi_frame_ptr->eth_hdr.src_mac[5]);

        // Additional information can be parsed and displayed here.
    }
}

void start_scan(const char *device) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    handle = pcap_open_live(device, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        exit(EXIT_FAILURE);
    }

    pcap_loop(handle, 0, packet_handler, NULL);
    pcap_close(handle);
}

int main(int argc, char *argv[]) {
    signal(SIGINT, handle_signal); // Set up signal handling

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <network-interface>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *device = argv[1];
    printf("Starting wireless network scan on interface: %s\n", device);
    
    start_scan(device);

    return 0;
}