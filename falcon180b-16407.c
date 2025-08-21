//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX 65535 // maximum port number

void scan(int sockfd, struct sockaddr_in *serv_addr, int port) {
    char send_data[1024];
    char recv_data[1024];
    int bytes_sent, bytes_recv;

    strcpy(send_data, "GET / HTTP/1.1\r\nHost: localhost\r\n\r\n"); // send GET request
    bytes_sent = send(sockfd, send_data, strlen(send_data), 0); // send data

    memset(recv_data, 0, sizeof(recv_data)); // clear buffer
    bytes_recv = recv(sockfd, recv_data, sizeof(recv_data), 0); // receive data

    if (bytes_recv > 0) {
        printf("Port %d is open\n", port);
    } else {
        printf("Port %d is closed\n", port);
    }
}

int main() {
    int sockfd, port;
    struct sockaddr_in serv_addr;
    sockfd = socket(AF_INET, SOCK_STREAM, 0); // create socket
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(0);
    }

    memset(&serv_addr, 0, sizeof(serv_addr)); // clear structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(0); // set port to 0 (automatically assign)
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) { // connect to server
        printf("Error connecting to server\n");
        exit(0);
    }

    for (port = 1; port <= MAX; port++) { // loop through all ports
        scan(sockfd, &serv_addr, port); // scan port
    }

    close(sockfd); // close socket
    return 0;
}