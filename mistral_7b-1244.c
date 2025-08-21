//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: minimalist
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int server_fd, new_socket, valread;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Server
    if ((server_fd = socket(AF_INET, SOCK_DGRAM, 0)) == 0)
        die("socket failed");

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt,
                   sizeof(opt)))
        die("setsockopt");

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
        die("bind failed");

    printf("Server listening on port %d\n", PORT);

    while (true) {
        valread = recvfrom(server_fd, buffer, BUFFER_SIZE, 0, NULL, NULL);
        if (valread == -1)
            die("recvfrom");

        printf("Message received: %s\n", buffer);
        memset(buffer, 0, BUFFER_SIZE);
    }

    // Client
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0)
        die("socket");

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    const char *message = "Hello, Server!";
    if (sendto(sock, message, strlen(message), 0, (struct sockaddr *)&address,
               sizeof(address)) < 0)
        die("sendto");

    printf("Message sent to server\n");

    close(sock);
    return 0;
}