//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <IP_address_range>\n", argv[0]);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // default port 80
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    // create a socket and connect to the specified IP address
    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // set up the buffer for reading and writing
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    // send a SYN packet to the target IP address
    send(sock, "SYN", 3, 0);

    // receive the response from the target IP address
    recv(sock, buffer, BUFFER_SIZE, 0);

    // parse the response to find the open ports and their protocols
    char *token = strtok(buffer, " ");
    while (token != NULL && token[0] != '\0') {
        if (strstr(token, "open") != NULL) {
            // extract the port number and protocol from the response
            char *port_str = strtok(token, ":");
            char *protocol_str = strtok(NULL, ":");
            int port = atoi(port_str);
            char protocol[5];
            memcpy(protocol, protocol_str, 4);
            protocol[4] = '\0';

            // print the open port and protocol
            printf("Port %d is open for protocol %s\n", port, protocol);
        }
        token = strtok(NULL, " ");
    }

    // close the socket
    close(sock);

    return 0;
}