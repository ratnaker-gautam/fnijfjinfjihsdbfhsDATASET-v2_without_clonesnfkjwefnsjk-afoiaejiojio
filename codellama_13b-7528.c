//Code Llama-13B DATASET v1.0 Category: Network Packet Monitoring ; Style: relaxed
// network_packet_monitor.c

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_PACKET_SIZE 1024

int main() {
    int sock, n;
    struct sockaddr_in server, client;
    char buffer[MAX_PACKET_SIZE];

    // create a UDP socket
    if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // set up address and port
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // listen for incoming packets
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Waiting for incoming packets...\n");

    // loop to receive and print incoming packets
    while (1) {
        n = recvfrom(sock, buffer, MAX_PACKET_SIZE, 0, (struct sockaddr *)&client, &n);
        if (n < 0) {
            perror("recvfrom failed");
            exit(1);
        }
        printf("Received packet from %s:%d\n", inet_ntoa(client.sin_addr), ntohs(client.sin_port));
        printf("Packet contents: %s\n", buffer);
    }

    // close the socket
    close(sock);

    return 0;
}