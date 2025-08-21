//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan (1024-65535)
#define HOST_ADDRESS "192.168.1.100" // target host IP address

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0); // create a socket
    if (sock < 0) { // error checking
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_address; // server address structure
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(80); // default port 80
    inet_pton(AF_INET, HOST_ADDRESS, &server_address.sin_addr);

    // connect to the target host
    if (connect(sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // scan for open ports
    for (int i = 1; i <= PORT_RANGE; i++) {
        struct sockaddr_in client_address; // client address structure
        client_address.sin_family = AF_INET;
        client_address.sin_port = htons(i);
        inet_pton(AF_INET, HOST_ADDRESS, &client_address.sin_addr);

        // send a SYN packet to the target host
        if (send(sock, (char *)&client_address, sizeof(client_address), 0) < 0) {
            perror("send failed");
            continue;
        }

        // wait for a response (if any)
        char buffer[2048];
        socklen_t client_len = sizeof(client_address);
        int client_status = recv(sock, buffer, 2048, 0);

        // check if a response was received
        if (client_status > 0) {
            printf("Port %d is open on %s\n", i, HOST_ADDRESS);
        }
    }

    // close the socket
    close(sock);

    return 0;
}