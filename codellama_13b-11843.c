//Code Llama-13B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define PORT 8080
#define MAX_CONNECTIONS 10
#define BUF_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void handle_connection(int sockfd) {
    int n;
    char buf[BUF_SIZE];

    while ((n = read(sockfd, buf, BUF_SIZE)) > 0) {
        printf("Received %d bytes from client\n", n);
        write(sockfd, buf, n);
    }

    if (n < 0) error("ERROR reading from socket");
}

int main(int argc, char *argv[]) {
    int sockfd, new_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t sin_size;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("ERROR opening socket");
    }

    memset(&server_addr, '0', sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("ERROR on binding");
    }

    listen(sockfd, MAX_CONNECTIONS);
    sin_size = sizeof(client_addr);

    while (1) {
        if ((new_fd = accept(sockfd, (struct sockaddr *)&client_addr, &sin_size)) < 0) {
            error("ERROR on accept");
        }

        handle_connection(new_fd);
        close(new_fd);
    }

    close(sockfd);
    return 0;
}