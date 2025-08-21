//Code Llama-13B DATASET v1.0 Category: Network Packet Monitoring ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define IP_PROTOCOL IPPROTO_TCP
#define IP_ADDRESS "127.0.0.1"
#define PORT 80

int main() {
    int sock;
    struct sockaddr_in server_address;
    char buffer[BUFFER_SIZE];

    // create socket
    sock = socket(AF_INET, SOCK_RAW, IP_PROTOCOL);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // set address and port
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = inet_addr(IP_ADDRESS);

    // bind socket to address and port
    if (bind(sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("bind");
        exit(1);
    }

    // set socket options
    int option = 1;
    if (setsockopt(sock, IPPROTO_IP, IP_HDRINCL, &option, sizeof(option)) < 0) {
        perror("setsockopt");
        exit(1);
    }

    // loop to receive data
    while (1) {
        int bytes_received = recvfrom(sock, buffer, BUFFER_SIZE, 0, (struct sockaddr *)&server_address, &(socklen_t){sizeof(server_address)});
        if (bytes_received < 0) {
            perror("recvfrom");
            exit(1);
        }

        // print received data
        printf("Received %d bytes: ", bytes_received);
        for (int i = 0; i < bytes_received; i++) {
            printf("%02X ", buffer[i]);
        }
        printf("\n");
    }

    // close socket
    close(sock);

    return 0;
}