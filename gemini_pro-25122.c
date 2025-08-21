//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
    // Create a raw socket
    int sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sock < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to the loopback interface
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = 0;
    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Set the socket to promiscuous mode
    int on = 1;
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on)) < 0) {
        perror("setsockopt");
        return EXIT_FAILURE;
    }

    // Receive and process ICMP packets
    while (1) {
        // Receive a packet
        char buf[65536];
        struct sockaddr_in from;
        socklen_t fromlen = sizeof(from);
        int nbytes = recvfrom(sock, buf, sizeof(buf), 0, (struct sockaddr *)&from, &fromlen);
        if (nbytes < 0) {
            perror("recvfrom");
            continue;
        }

        // Check if the packet is an ICMP echo request
        if (buf[0] == 0x08 && buf[1] == 0x00) {
            // Send an ICMP echo reply
            char reply[65536];
            memcpy(reply, buf, nbytes);
            reply[0] = 0x00;
            reply[1] = 0x00;
            if (sendto(sock, reply, nbytes, 0, (struct sockaddr *)&from, fromlen) < 0) {
                perror("sendto");
                continue;
            }
        }
    }

    // Close the socket
    close(sock);

    return EXIT_SUCCESS;
}