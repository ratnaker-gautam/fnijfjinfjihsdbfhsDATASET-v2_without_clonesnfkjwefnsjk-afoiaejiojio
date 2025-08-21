//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BACKLOG 5
#define BUFFER_SIZE 1024

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    char *home_page = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: %d\r\nConnection: close\r\n\r\n<html>\r\n<head>\r\n<title>Welcome to the Post-Apocalyptic Web Server</title>\r\n</head>\r\n<body>\r\n<h1>Welcome to the Post-Apocalyptic Web Server</h1>\r\n<p>This is a simple web server running in a post-apocalyptic world where resources are scarce and survival is the only goal.</p>\r\n</body>\r\n</html>";
    int home_page_len = strlen(home_page);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        socklen_t addr_len = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &addr_len);
        if (newsockfd == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        send(newsockfd, home_page, home_page_len, 0);

        close(newsockfd);
    }

    return 0;
}