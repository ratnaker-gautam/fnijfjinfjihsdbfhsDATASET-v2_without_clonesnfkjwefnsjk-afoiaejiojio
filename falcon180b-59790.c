//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: artistic
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_SNAPLEN 65535
#define TRUE 1
#define FALSE 0

void got_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet captured:\n");
    printf("Length: %d\n", header->len);
    printf("Data:\n");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", (int) packet[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char *dev = "eth0";
    int snaplen = MAX_SNAPLEN;
    int promisc = 1;
    int to_ms = 1000;
    int ret;
    
    handle = pcap_open_live(dev, snaplen, promisc, to_ms, errbuf);
    if (handle == NULL) {
        printf("Error opening device: %s\n", errbuf);
        exit(1);
    }
    
    if (pcap_setfilter(handle, "tcp port 80")!= 0) {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }
    
    ret = pcap_loop(handle, 0, got_packet, NULL);
    
    if (ret!= 0) {
        printf("Error while capturing packets: %s\n", pcap_geterr(handle));
        exit(1);
    }
    
    pcap_close(handle);
    printf("Packet capture completed successfully!\n");
    
    return 0;
}