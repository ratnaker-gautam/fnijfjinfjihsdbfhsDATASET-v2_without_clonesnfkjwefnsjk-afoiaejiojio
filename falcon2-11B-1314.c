//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

// Function to send data to the server
void sendData(int sockfd, char *msg) {
    int len = strlen(msg);
    write(sockfd, msg, len);
}

// Function to receive data from the server
void receiveData(int sockfd, char *buf, int size) {
    int n = read(sockfd, buf, size);
    if (n == -1) {
        perror("Error reading from socket");
        exit(1);
    }
}

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char recv_buf[1024];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Error opening socket");
        exit(1);
    }

    // Set up server address structure
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(110); // Default port for POP3
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("Invalid address");
        exit(1);
    }

    // Connect to server
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error connecting");
        exit(1);
    }

    // Send username and password
    sendData(sockfd, "USER test\r\n");
    sendData(sockfd, "PASS test\r\n");

    // Receive response
    receiveData(sockfd, recv_buf, sizeof(recv_buf));
    printf("Response from server: %s\n", recv_buf);

    // Close connection
    close(sockfd);

    return 0;
}