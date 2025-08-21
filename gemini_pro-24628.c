//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: distributed
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_BYTES 2048

// Function to handle incoming packets
void packet_handler(u_char *arg, const struct pcap_pkthdr *header, const u_char *packet) {
    // Get the interface and packet length
    char *interface = (char *)arg;
    int packet_len = header->len;

    // Print the interface and packet length
    printf("Received packet on interface %s with length %d\n", interface, packet_len);

    // Extract the IP addresses from the packet
    struct sockaddr_in *ip_src = (struct sockaddr_in *)&packet[14];
    struct sockaddr_in *ip_dst = (struct sockaddr_in *)&packet[16];

    // Convert the IP addresses to strings
    char src_ip[INET_ADDRSTRLEN];
    char dst_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &ip_src->sin_addr, src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &ip_dst->sin_addr, dst_ip, INET_ADDRSTRLEN);

    // Print the IP addresses
    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n", dst_ip);

    // Extract the port numbers from the packet
    u_int16_t src_port = *(u_int16_t *)&packet[34];
    u_int16_t dst_port = *(u_int16_t *)&packet[36];

    // Convert the port numbers to strings
    char src_port_str[6];
    char dst_port_str[6];
    sprintf(src_port_str, "%d", src_port);
    sprintf(dst_port_str, "%d", dst_port);

    // Print the port numbers
    printf("Source port: %s\n", src_port_str);
    printf("Destination port: %s\n", dst_port_str);

    // Print the packet data
    printf("Packet data:\n");
    for (int i = 0; i < packet_len; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

int main(int argc, char **argv) {
    // Check if the user has provided an interface
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    // Get the interface name from the user
    char *interface = argv[1];

    // Open the interface for packet capture
    pcap_t *handle = pcap_open_live(interface, MAX_BYTES, 1, 1000, NULL);
    if (handle == NULL) {
        fprintf(stderr, "Error opening interface %s: %s\n", interface, pcap_geterr(handle));
        return 1;
    }

    // Start the packet capture loop
    pcap_loop(handle, -1, packet_handler, (u_char *)interface);

    // Close the interface
    pcap_close(handle);

    return 0;
}