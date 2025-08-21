//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <string.h>
#include <errno.h>

#define MAX_BUFFER_SIZE 1024
#define QOS_PORT 10000

struct sockaddr_in server_addr;
int sock_fd;
char buffer[MAX_BUFFER_SIZE];

void error_handling(char *message) {
    perror(message);
    exit(1);
}

int main(int argc, char **argv) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <IP_address>\n", argv[0]);
        exit(1);
    }

    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd == -1) {
        error_handling("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(QOS_PORT);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    if (connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error_handling("connect failed");
    }

    while (1) {
        bzero(buffer, MAX_BUFFER_SIZE);
        if (recv(sock_fd, buffer, MAX_BUFFER_SIZE, 0) == -1) {
            error_handling("recv failed");
        }
        printf("%s", buffer);
    }

    close(sock_fd);
    return 0;
}