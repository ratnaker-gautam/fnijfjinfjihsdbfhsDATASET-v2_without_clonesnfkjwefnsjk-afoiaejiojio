//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <arpa/inet.h>

// Function to send data over TCP connection
void sendData(int sockfd, char *data) {
    int sent = send(sockfd, data, strlen(data), 0);
    if (sent == -1) {
        perror("Error sending data");
        exit(1);
    }
}

// Function to receive data over TCP connection
void receiveData(int sockfd) {
    char buffer[1024];
    int received = recv(sockfd, buffer, sizeof(buffer), 0);
    if (received == -1) {
        perror("Error receiving data");
        exit(1);
    }
    printf("Received data: %s\n", buffer);
}

// Main function
int main() {
    int sockfd;
    struct sockaddr_in server;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Error creating socket");
        exit(1);
    }

    // Set up server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8888);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sockfd, (struct sockaddr*)&server, sizeof(server)) == -1) {
        perror("Error connecting to server");
        exit(1);
    }

    // Send data to server
    char data[] = "Hello, server!";
    sendData(sockfd, data);

    // Receive data from server
    receiveData(sockfd);

    // Close socket
    close(sockfd);

    return 0;
}