//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_PACKET_SIZE 1024

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_PACKET_SIZE];
    socklen_t client_len = sizeof(struct sockaddr_in);
    int client_sock = accept(sock, (struct sockaddr *)&server_addr, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        int bytes_read = read(client_sock, buffer, MAX_PACKET_SIZE);
        if (bytes_read < 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        }

        // Check if the packet is a SYN packet
        if (bytes_read == 12) {
            char *syn_packet = buffer;
            if (memcmp(syn_packet, "SYN", 3) == 0) {
                // Allow the SYN packet to pass through
                printf("Allowed SYN packet from %s\n", inet_ntoa(server_addr.sin_addr));
            } else {
                // Drop any other packets
                printf("Dropped non-SYN packet from %s\n", inet_ntoa(server_addr.sin_addr));
                close(client_sock);
            }
        } else {
            // Drop any packets that are not of the expected size
            printf("Dropped packet of wrong size from %s\n", inet_ntoa(server_addr.sin_addr));
            close(client_sock);
        }
    }

    close(sock);
    return 0;
}