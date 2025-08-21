//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <server_address> <username> <password>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *server_address = argv[1];
    char *username = argv[2];
    char *password = argv[3];

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(110);
    server_addr.sin_addr.s_addr = inet_addr(server_address);
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Receive the welcome message
    char buf[1024];
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buf);

    // Send the USER command
    sprintf(buf, "USER %s\r\n", username);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response to the USER command
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buf);

    // Send the PASS command
    sprintf(buf, "PASS %s\r\n", password);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response to the PASS command
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buf);

    // Send the STAT command
    if (send(sockfd, "STAT\r\n", strlen("STAT\r\n"), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response to the STAT command
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buf);

    // Send the LIST command
    if (send(sockfd, "LIST\r\n", strlen("LIST\r\n"), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response to the LIST command
    while (1) {
        if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
            perror("recv");
            return EXIT_FAILURE;
        }
        printf("%s", buf);
        if (strcmp(buf, ".\r\n") == 0) {
            break;
        }
    }

    // Send the QUIT command
    if (send(sockfd, "QUIT\r\n", strlen("QUIT\r\n"), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}