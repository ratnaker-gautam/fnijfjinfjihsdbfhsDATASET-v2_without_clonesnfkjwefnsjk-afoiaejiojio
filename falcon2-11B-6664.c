//Falcon2-11B DATASET v1.0 Category: Internet Speed Test Application ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

int main(int argc, char *argv[])
{
    // Create a TCP/IP socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Failed to create socket\n");
        return 1;
    }

    // Initialize the socket to listen on a specific port
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the specified address and port
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Failed to bind socket\n");
        return 1;
    }

    // Listen for incoming connections
    int backlog = 5;
    if (listen(sockfd, backlog) < 0) {
        printf("Failed to listen on socket\n");
        return 1;
    }

    printf("Listening for incoming connections...\n");

    // Accept incoming connections and print client information
    while (1) {
        struct sockaddr_in cli_addr;
        int cli_len = sizeof(cli_addr);
        socklen_t addr_len = sizeof(cli_addr);
        int cli_sockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &cli_len);
        if (cli_sockfd < 0) {
            printf("Failed to accept connection\n");
            continue;
        }

        printf("Connected by %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        // Read data from the client and print it
        char buf[1024];
        while (read(cli_sockfd, buf, sizeof(buf)) > 0) {
            printf("%s", buf);
        }

        // Close the client connection
        close(cli_sockfd);
    }

    close(sockfd);
    return 0;
}