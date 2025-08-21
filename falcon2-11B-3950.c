//Falcon2-11B DATASET v1.0 Category: Port Scanner ; Style: Sherlock Holmes
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>

int scan_port(const char* host, int port) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        return 1;
    }

    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr(host);

    if (connect(sockfd, (struct sockaddr*)&server, sizeof(server)) < 0) {
        perror("ERROR connecting to server");
        return 1;
    }

    char buffer[256];
    int bytes_read = read(sockfd, buffer, sizeof(buffer));

    printf("Connection to port %d established!\n", port);
    printf("Received: %s\n", buffer);

    close(sockfd);
    return 0;
}

int main() {
    int sockfd;
    struct sockaddr_in server;
    socklen_t server_len = sizeof(server);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        return 1;
    }

    int yes = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int)) < 0) {
        perror("ERROR setting socket option");
        return 1;
    }

    if (bind(sockfd, (struct sockaddr*)&server, sizeof(server)) < 0) {
        perror("ERROR binding to port");
        return 1;
    }

    if (listen(sockfd, 5) < 0) {
        perror("ERROR listening for connections");
        return 1;
    }

    int client_fd;
    while ((client_fd = accept(sockfd, (struct sockaddr*)&server, &server_len)) > 0) {
        int port = ntohs(server.sin_port);
        scan_port(inet_ntoa(server.sin_addr), port);
        close(client_fd);
    }

    close(sockfd);
    return 0;
}