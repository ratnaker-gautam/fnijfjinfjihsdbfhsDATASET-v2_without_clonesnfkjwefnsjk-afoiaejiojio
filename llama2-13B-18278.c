//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, port;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    if (argc < 2) {
        printf("Usage: %s <host_ip>\n", argv[0]);
        return 1;
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);
    server_addr.sin_port = htons(80); // default port

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        return 1;
    }

    // send SYN packet to server
    send(sock, "SYN", 3, 0);

    // receive response from server
    recv(sock, buffer, BUFFER_SIZE, 0);

    // check if response is ACK or RST
    if (ntohl(buffer[0]) == 0x00010000) { // ACK
        printf("Port %d is open\n", ntohs(server_addr.sin_port));
    } else if (ntohl(buffer[0]) == 0x00040000) { // RST
        printf("Port %d is closed\n", ntohs(server_addr.sin_port));
    } else {
        printf("Unknown response from server: %04x\n", ntohl(buffer[0]));
    }

    // close connection
    close(sock);

    return 0;
}