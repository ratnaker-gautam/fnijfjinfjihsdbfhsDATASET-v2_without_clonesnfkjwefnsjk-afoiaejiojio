//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_BUFFER 1024
#define MAX_PINGS 5

void print_help(char *program_name) {
    printf("Usage: %s <host>\n", program_name);
    printf("Example: %s www.google.com\n", program_name);
}

void ping(char *host) {
    int sock;
    struct sockaddr_in server;
    char buffer[MAX_BUFFER];
    int bytes_sent, bytes_received;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(80);
    server.sin_addr.s_addr = inet_addr(host);

    if (connect(sock, (struct sockaddr *) &server, sizeof(server)) < 0) {
        perror("connect");
        exit(1);
    }

    for (int i = 0; i < MAX_PINGS; i++) {
        printf("Ping #%d: ", i + 1);
        fflush(stdout);

        bytes_sent = send(sock, "GET / HTTP/1.0\r\n\r\n", 16, 0);
        if (bytes_sent < 0) {
            perror("send");
            exit(1);
        }

        bytes_received = recv(sock, buffer, MAX_BUFFER, 0);
        if (bytes_received < 0) {
            perror("recv");
            exit(1);
        }

        printf("Received %d bytes\n", bytes_received);
        printf("%s\n", buffer);
    }

    close(sock);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_help(argv[0]);
        return 1;
    }

    ping(argv[1]);

    return 0;
}