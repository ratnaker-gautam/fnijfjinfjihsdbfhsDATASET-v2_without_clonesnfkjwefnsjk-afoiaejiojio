//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <ctype.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>

#define MAX_PACKET_SIZE 65536
#define MAX_FILTER_SIZE 100
#define MAX_FILTER_BYTES 20
#define MAX_FILTER_PORT 10

pcap_t *handle;
char errbuf[PCAP_ERRBUF_SIZE];
char filter_buf[MAX_FILTER_SIZE];
struct bpf_program filter;

void print_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    int len = header->caplen;
    const u_char *data = packet;
    char src_ip[16], dst_ip[16];
    char src_port[6], dst_port[6];
    inet_ntop(AF_INET, &(((struct iphdr*)data)->saddr), src_ip, sizeof(src_ip));
    inet_ntop(AF_INET, &(((struct iphdr*)data)->daddr), dst_ip, sizeof(dst_ip));
    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n", dst_ip);
    printf("Source Port: %s\n", src_port);
    printf("Destination Port: %s\n", dst_port);
    printf("Payload: ");
    for (int i = 0; i < len; i++) {
        if (isprint(data[i])) {
            printf("%c", data[i]);
        } else {
            printf(".");
        }
    }
    printf("\n");
}

int compile_filter(const char *filter_str) {
    char *program;
    int optimize = 1;
    int netmask = 0xffffff;

    if (pcap_compile(handle, &filter, filter_str, optimize, netmask) == -1) {
        pcap_perror(handle, "Error compiling filter");
        return -1;
    }

    return 0;
}

int set_filter(const char *filter_str) {
    if (compile_filter(filter_str) == -1) {
        return -1;
    }

    if (pcap_setfilter(handle, &filter) == -1) {
        pcap_perror(handle, "Error setting filter");
        return -1;
    }

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <interface> <filter>\n", argv[0]);
        return 1;
    }

    handle = pcap_open_live(argv[1], MAX_PACKET_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        printf("Error opening interface: %s\n", errbuf);
        return 1;
    }

    if (set_filter(argv[2]) == -1) {
        return 1;
    }

    pcap_loop(handle, -1, print_packet, NULL);

    pcap_close(handle);

    return 0;
}