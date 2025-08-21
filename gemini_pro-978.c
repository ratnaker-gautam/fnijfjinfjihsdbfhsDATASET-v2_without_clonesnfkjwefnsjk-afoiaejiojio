//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>

void callback(u_char *user, const struct pcap_pkthdr *header, const u_char *packet) {
    int i;
    printf("Packet captured at %s\n", ctime((const time_t *)&header->ts.tv_sec));
    printf("Packet size: %d bytes\n", header->len);
    printf("Destination MAC address: ");
    for (i = 0; i < 6; i++) {
        printf("%02x", packet[i]);
        if (i < 5) {
            printf(":");
        }
    }
    printf("\n");
    printf("Source MAC address: ");
    for (i = 6; i < 12; i++) {
        printf("%02x", packet[i]);
        if (i < 11) {
            printf(":");
        }
    }
    printf("\n");
    printf("EtherType: %04x\n", (packet[12] << 8) | packet[13]);
    printf("IP Version: %d\n", (packet[14] & 0xf0) >> 4);
    printf("IP Header Length: %d bytes\n", (packet[14] & 0x0f) * 4);
    printf("IP Source Address: %d.%d.%d.%d\n", packet[26], packet[27], packet[28], packet[29]);
    printf("IP Destination Address: %d.%d.%d.%d\n", packet[30], packet[31], packet[32], packet[33]);
    printf("TCP Source Port: %d\n", (packet[34] << 8) | packet[35]);
    printf("TCP Destination Port: %d\n", (packet[36] << 8) | packet[37]);
    printf("TCP Sequence Number: %u\n", (packet[38] << 24) | (packet[39] << 16) | (packet[40] << 8) | packet[41]);
    printf("TCP Acknowledgment Number: %u\n", (packet[42] << 24) | (packet[43] << 16) | (packet[44] << 8) | packet[45]);
    printf("TCP Header Length: %d bytes\n", ((packet[46] & 0xf0) >> 4) * 4);
    printf("TCP Flags: %x\n", packet[47]);
    printf("TCP Window Size: %d\n", (packet[48] << 8) | packet[49]);
    printf("TCP Checksum: %x\n", (packet[50] << 8) | packet[51]);
    printf("TCP Urgent Pointer: %d\n", (packet[52] << 8) | packet[53]);
    if (packet[46] & 0x0f) {
        printf("TCP Options:\n");
        for (i = 54; i < header->len; i++) {
            printf("    %02x\n", packet[i]);
        }
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        return -1;
    }
    char *interface = argv[1];
    pcap_t *handle = pcap_open_live(interface, BUFSIZ, 1, 1000, NULL);
    if (handle == NULL) {
        perror("pcap_open_live");
        return -1;
    }
    pcap_loop(handle, 10, callback, NULL);
    pcap_close(handle);
    return 0;
}