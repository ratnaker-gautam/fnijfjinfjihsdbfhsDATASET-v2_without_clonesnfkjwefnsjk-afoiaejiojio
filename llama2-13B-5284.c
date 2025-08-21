//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void) {
    int sockfd, port;
    struct sockaddr_in server_addr;
    char port_list[PORT_RANGE];
    char *port_list_ptr = port_list;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080); // listen on port 8080
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr); // listen on local host

    // Bind the socket to the address and port
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, PORT_RANGE) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    printf("Waiting for incoming connections...\n");
    sockfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
    if (sockfd < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Print the connected port
    port = ntohs(server_addr.sin_port);
    printf("Connected on port %d\n", port);

    // Scan for open ports on the target host
    printf("Scanning for open ports...\n");
    port_list_ptr = port_list;
    for (int i = 0; i < PORT_RANGE; i++) {
        port_list_ptr += sprintf(port_list_ptr, "%d ", i);
    }
    port_list_ptr[-1] = '\0';

    // Send a SYN packet to each port on the target host
    for (int i = 0; i < PORT_RANGE; i++) {
        if (send(sockfd, port_list[i], 1, 0) < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }
    }

    // Receive the SYN-ACK packet from the target host
    char buffer[1024];
    int bytes_received = recv(sockfd, buffer, 1024, 0);
    if (bytes_received < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    // Print the open ports on the target host
    printf("Open ports on target host: ");
    for (int i = 0; i < PORT_RANGE; i++) {
        if (buffer[i] == '1') {
            printf("%d ", i);
        }
    }
    printf("\n");

    // Close the socket
    close(sockfd);

    return 0;
}