//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOSTNAME 64

struct host_info {
    int port;
    char hostname[MAX_HOSTNAME];
};

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct host_info host_list[PORT_RANGE];
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    int i, j, count = 0;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }

    // Loop through the range of ports and perform the scan
    for (i = 0; i < PORT_RANGE; i++) {
        host_list[i].port = i + 1;
        host_list[i].hostname[0] = '\0';

        // Connect to the host and port
        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("connecting failed");
            continue;
        }

        // Receive the hostname
        recvfrom(sock, (char *)&host_list[i].hostname, sizeof(host_list[i].hostname), 0,
                 (struct sockaddr *)&client_addr, &client_len);

        // Print the hostname and port
        printf("%s:%d\n", host_list[i].hostname, host_list[i].port);

        // Close the connection
        close(sock);
    }

    // Clean up and exit
    close(sock);
    return 0;
}