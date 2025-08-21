//Code Llama-13B DATASET v1.0 Category: Network Packet Monitoring ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUF_SIZE 1024
#define PORT 12345

int main(int argc, char *argv[]) {
    // create a raw socket
    int sock = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sock < 0) {
        perror("socket() failed");
        exit(1);
    }

    // set socket options
    int optval = 1;
    if (setsockopt(sock, SOL_SOCKET, SO_BROADCAST, &optval, sizeof(optval)) < 0) {
        perror("setsockopt() failed");
        exit(1);
    }

    // bind socket to port
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind() failed");
        exit(1);
    }

    // listen for incoming connections
    if (listen(sock, 1) < 0) {
        perror("listen() failed");
        exit(1);
    }

    // accept incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("accept() failed");
        exit(1);
    }

    // receive data from client
    char buf[BUF_SIZE];
    int n = recv(client_sock, buf, BUF_SIZE, 0);
    if (n < 0) {
        perror("recv() failed");
        exit(1);
    }

    // print received data
    printf("Received data: %s\n", buf);

    // send data back to client
    char msg[] = "Hello, client!";
    n = send(client_sock, msg, strlen(msg), 0);
    if (n < 0) {
        perror("send() failed");
        exit(1);
    }

    // close socket
    close(client_sock);
    close(sock);

    return 0;
}