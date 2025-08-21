//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int socket_fd, port_number;
    struct sockaddr_in server_address;
    char message[] = "Subject: Hello World\r\n\r\nHello World";

    // Create a socket
    if ((socket_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Assign address
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = inet_addr("127.0.0.1"); // Change this to the IP of the SMTP server
    server_address.sin_port = htons(25);

    // Connect to server
    if (connect(socket_fd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    // Send message
    if (send(socket_fd, message, strlen(message), 0) < 0) {
        perror("Error sending message");
        exit(1);
    }

    // Receive message
    if (recv(socket_fd, message, sizeof(message), 0) < 0) {
        perror("Error receiving message");
        exit(1);
    }

    // Close socket
    close(socket_fd);

    printf("Received: %s\n", message);

    return 0;
}