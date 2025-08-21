//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define PAYLOAD_SIZE 512
#define DATA_FILE "surprise.dat"

int main() {
    int sockfd, new_sockfd, valread;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char payload[PAYLOAD_SIZE] = {0};
    char *hello = "SURPRISE!";
    char *message = "Welcome to the Surprising Server!\n";

    // Creating socket file descriptor
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port 8080
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    // Accepting new connection
    if ((new_sockfd = accept(sockfd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Receiving the payload from the client
    valread = recv(new_sockfd, payload, PAYLOAD_SIZE, 0);
    printf("Payload received: %s\n", payload);

    // Writing the received payload to the surprise.dat file
    int fd = open(DATA_FILE, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    write(fd, payload, strlen(payload));
    close(fd);

    // Sending the surprise message to the client
    send(new_sockfd, hello, strlen(hello), 0);
    send(new_sockfd, message, strlen(message), 0);

    // Closing the connection
    close(new_sockfd);
    close(sockfd);

    // Reading the surprise.dat file and sending its content to the client
    fd = open(DATA_FILE, O_RDONLY);
    if (fd > 0) {
        ssize_t n;
        char file_data[1024];
        while ((n = read(fd, file_data, sizeof(file_data))) > 0) {
            send(sockfd, file_data, n, 0);
        }
        close(fd);
    }

    printf("Surprise sent! Exiting...\n");
    return 0;
}