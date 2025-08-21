//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <target_hostname>\n", argv[0]);
        return 1;
    }

    // Initialize the socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 2;
    }

    // Resolve the target hostname to an IP address
    struct hostent* host;
    char* ip = NULL;
    host = gethostbyname(argv[1], &ip);
    if (host == NULL) {
        perror("gethostbyname() failed");
        return 3;
    }

    // Connect to the target port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, ip, &server_addr.sin_addr);
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        return 4;
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen() failed");
        return 5;
    }

    printf("Listening on port %d...\n", sock);

    // Accept an incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr*)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("accept() failed");
        return 6;
    }

    // Read data from the client
    char buffer[BUFFER_SIZE];
    int bytes_read = read(client_sock, buffer, BUFFER_SIZE);
    if (bytes_read < 0) {
        perror("read() failed");
        return 7;
    }

    // Print the received data
    printf("Received message: %s\n", buffer);

    // Close the client socket
    close(client_sock);

    // Close the server socket
    close(sock);

    return 0;
}