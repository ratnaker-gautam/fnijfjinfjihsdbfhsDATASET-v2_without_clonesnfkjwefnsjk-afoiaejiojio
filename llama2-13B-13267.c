//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define MAX_HOST_LENGTH 256
#define MAX_PORTS 65536

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        return 1;
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(80),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    // Generate a random port range
    int start_port = rand() % MAX_PORTS;
    int end_port = start_port + rand() % MAX_PORTS;

    // Scan for open ports within the range
    for (int port = start_port; port <= end_port; port++) {
        struct sockaddr_in client_addr = {
            .sin_family = AF_INET,
            .sin_port = htons(port),
            .sin_addr.s_addr = INADDR_ANY
        };

        int client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("socket creation failed");
            continue;
        }

        int connect_status = connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr));
        if (connect_status < 0) {
            perror("connect failed");
            close(client_sock);
            continue;
        }

        // Send a SYN packet to the server
        char send_buffer[] = "Hello, server!";
        send(client_sock, send_buffer, strlen(send_buffer), 0);

        // Receive the response from the server
        char recv_buffer[1024];
        recv(client_sock, recv_buffer, 1024, 0);

        // Print the response from the server
        printf("Server response: %s\n", recv_buffer);

        // Close the socket
        close(client_sock);
    }

    // Close the listening socket
    close(sock);

    return 0;
}