//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan (1024-65535)

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        return 1;
    }

    // create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        return 2;
    }

    // set the IP address and port number
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0); // any available port
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    // connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        close(sock);
        return 3;
    }

    // scan the range of ports
    for (int port = 1; port < PORT_RANGE; port++) {
        // send a SYN packet to the server
        struct sockaddr_in client_addr;
        memset(&client_addr, 0, sizeof(client_addr));
        client_addr.sin_family = AF_INET;
        client_addr.sin_port = htons(port);
        inet_pton(AF_INET, "127.0.0.1", &client_addr.sin_addr);

        // send the SYN packet
        if (send(sock, (void *)&client_addr, sizeof(client_addr), 0) < 0) {
            perror("send failed");
            continue;
        }

        // wait for the server's response
        char buffer[2048];
        socklen_t client_len = sizeof(client_addr);
        if (recv(sock, (void *)buffer, 2048, 0) < 0) {
            perror("recv failed");
            continue;
        }

        // print the server's response
        printf("Received response from %s:%d: %s\n",
               inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port), buffer);
    }

    // close the socket
    close(sock);

    return 0;
}