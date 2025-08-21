//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: genius
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int socket_fd, port, bytes_received, n;
    char buffer[100];
    struct sockaddr_in server_address;

    if ((socket_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error opening socket");
        exit(EXIT_FAILURE);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(25); // port for SMTP

    if (inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr) <= 0) {
        perror("Invalid address/port");
        exit(EXIT_FAILURE);
    }

    if (connect(socket_fd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Error connecting");
        exit(EXIT_FAILURE);
    }

    bzero(buffer, sizeof(buffer));

    printf("Enter message: ");
    fgets(buffer, sizeof(buffer), stdin);

    bytes_received = send(socket_fd, buffer, strlen(buffer), 0);
    if (bytes_received < 0) {
        perror("Error sending data");
        exit(EXIT_FAILURE);
    }

    bzero(buffer, sizeof(buffer));

    bytes_received = recv(socket_fd, buffer, sizeof(buffer), 0);
    if (bytes_received < 0) {
        perror("Error receiving data");
        exit(EXIT_FAILURE);
    }

    printf("Received: %s\n", buffer);

    close(socket_fd);
    return 0;
}