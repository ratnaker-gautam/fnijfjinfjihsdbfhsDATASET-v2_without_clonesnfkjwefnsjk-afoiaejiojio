//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

const int PORT = 8080;
const char* PROXY_SERVER = "192.168.1.1";

void proxy(int client_sockfd, int server_sockfd) {
    char buf[1024];
    int n;
    while ((n = read(client_sockfd, buf, sizeof(buf))) > 0) {
        write(server_sockfd, buf, n);
    }
    close(client_sockfd);
    close(server_sockfd);
}

int main() {
    int server_sockfd;
    int client_sockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];
    int n;

    if ((server_sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(PROXY_SERVER);

    if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_sockfd, 5) == -1) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        if ((client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, (socklen_t*)&n)) == -1) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        pid_t pid = fork();
        if (pid == 0) {
            proxy(client_sockfd, server_sockfd);
            exit(0);
        }
    }
}