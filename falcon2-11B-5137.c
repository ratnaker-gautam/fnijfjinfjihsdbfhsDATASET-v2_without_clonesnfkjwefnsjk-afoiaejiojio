//Falcon2-11B DATASET v1.0 Category: Website Uptime Monitor ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

#define PORT 80

int main()
{
    // Create socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Prepare address struct
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);
    address.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to address
    if (bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Waiting for incoming connections...\n");

    struct sockaddr_in client_address;
    socklen_t client_len = sizeof(client_address);
    int client_fd = accept(sockfd, (struct sockaddr *)&client_address, &client_len);
    if (client_fd < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    char hostname[256];
    char url[256];
    char response[1024];

    while (1) {
        printf("Incoming connection from %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));

        // Get hostname from client
        recv(client_fd, hostname, sizeof(hostname), 0);

        // Get URL from client
        recv(client_fd, url, sizeof(url), 0);

        // Make HTTP request to URL
        FILE *fp = NULL;
        if ((fp = fopen(url, "r"))!= NULL) {
            fgets(response, sizeof(response), fp);
            fclose(fp);

            // Send HTTP response to client
            send(client_fd, response, strlen(response), 0);
        } else {
            sprintf(response, "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n<h1>404 Not Found</h1>");
            send(client_fd, response, strlen(response), 0);
        }

        close(client_fd);
    }

    close(sockfd);
    return 0;
}