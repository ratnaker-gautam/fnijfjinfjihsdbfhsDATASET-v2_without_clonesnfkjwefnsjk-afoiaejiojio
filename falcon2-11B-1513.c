//Falcon2-11B DATASET v1.0 Category: Internet Speed Test Application ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_PACKET_SIZE 1024
#define PORT 8080
#define MAX_RECEIVE_PACKETS 5
#define MAX_TIMEOUT 3

int main() {
    // Creating socket
    int sockfd, client_fd, numbytes;
    struct sockaddr_in serveraddr, clientaddr;
    socklen_t sin_size;

    // Creating socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Filling server address structure
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = INADDR_ANY;
    serveraddr.sin_port = htons(PORT);

    // Binding socket to the address
    if (bind(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening on socket
    if (listen(sockfd, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Waiting for connection...\n");
    sin_size = sizeof(clientaddr);
    client_fd = accept(sockfd, (struct sockaddr *)&clientaddr, &sin_size);
    if (client_fd < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    printf("Connected to client!\n");

    // Sending data to client
    char packet[MAX_PACKET_SIZE];
    for (int i = 0; i < MAX_RECEIVE_PACKETS; i++) {
        bzero(packet, sizeof(packet));
        sprintf(packet, "Data Packet #%d", i + 1);
        if ((numbytes = write(client_fd, packet, sizeof(packet))) < 0) {
            perror("write failed");
            exit(EXIT_FAILURE);
        }
        sleep(1);
    }

    // Receiving data from client
    char buffer[MAX_PACKET_SIZE];
    for (int i = 0; i < MAX_RECEIVE_PACKETS; i++) {
        bzero(buffer, sizeof(buffer));
        if ((numbytes = read(client_fd, buffer, sizeof(buffer))) < 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        }
        printf("Received packet #%d: %s\n", i + 1, buffer);
        sleep(1);
    }

    // Closing connection
    close(client_fd);
    close(sockfd);

    return 0;
}