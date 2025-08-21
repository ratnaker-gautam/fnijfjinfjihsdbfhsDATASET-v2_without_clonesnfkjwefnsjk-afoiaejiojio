//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>

#define MAX_DATA_LEN 2048
#define SNAPLEN 65535
#define TRUE 1
#define FALSE 0

// Function to print the packet data
void print_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet Length: %d\n", header->len);
    printf("Packet Data:\n");
    int i = 0;
    while (i < header->len) {
        printf("%02X ", packet[i]);
        i++;
        if ((i % 16) == 0) {
            printf("\n");
        }
    }
}

// Function to log the packet data to a file
void log_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    FILE *log_file;
    log_file = fopen("packet_log.txt", "a");
    fprintf(log_file, "Packet Length: %d\n", header->len);
    fprintf(log_file, "Packet Data:\n");
    int i = 0;
    while (i < header->len) {
        fprintf(log_file, "%02X ", packet[i]);
        i++;
        if ((i % 16) == 0) {
            fprintf(log_file, "\n");
        }
    }
    fclose(log_file);
}

// Function to handle the packet data
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet received!\n");
    print_packet(args, header, packet);
    log_packet(args, header, packet);
}

// Main function to capture and analyze network packets
int main(int argc, char *argv[]) {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    handle = pcap_open_live(dev, SNAPLEN, TRUE, 1000, errbuf);
    if (handle == NULL) {
        printf("Error opening network device: %s\n", errbuf);
        return 1;
    }
    printf("Network device opened successfully!\n");
    pcap_loop(handle, -1, packet_handler, NULL);
    pcap_close(handle);
    return 0;
}