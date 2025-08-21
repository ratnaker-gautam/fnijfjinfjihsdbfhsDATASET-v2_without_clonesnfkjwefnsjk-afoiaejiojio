//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netdb.h>
#include <errno.h>

#define MAX_DATA_SIZE 1024
#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char data[MAX_DATA_SIZE];
    int data_size;
    int ret;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    // Connect to server
    ret = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send data to server
    strcpy(data, "GET / HTTP/1.1\r\nHost: localhost\r\nConnection: close\r\n\r\n");
    data_size = strlen(data);
    ret = send(sock, data, data_size, 0);
    if (ret == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive data from server
    memset(data, 0, MAX_DATA_SIZE);
    data_size = recv(sock, data, MAX_DATA_SIZE, 0);
    if (data_size == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print received data
    printf("Received data:\n%s\n", data);

    // Close socket
    close(sock);

    return 0;
}