//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: systematic
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PKT_SIZE 65535
#define MAX_FILTER_SIZE 1000

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet received:\n");
    printf("Size: %d\n", header->len);
    printf("Data: ");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_exp[MAX_FILTER_SIZE];

    // Open the network interface
    handle = pcap_open_live("eth0", 65535, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error opening network interface: %s\n", errbuf);
        exit(1);
    }

    // Set the filter expression
    strcpy(filter_exp, "tcp port 80");

    // Compile the filter expression
    char filter_program[MAX_FILTER_SIZE];
    if (pcap_compile(handle, &filter_program, filter_exp, 1, PCAP_NETMASK_UNKNOWN) == -1) {
        printf("Error compiling filter expression: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set the filter
    if (pcap_setfilter(handle, &filter_program) == -1) {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Start capturing packets
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the network interface
    pcap_close(handle);

    return 0;
}