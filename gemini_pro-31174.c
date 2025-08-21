//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 110

int main() {
    // Create a socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the POP3 server.
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servaddr.sin_port = htons(PORT);
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Send the USER command.
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    sprintf(buffer, "USER username\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the server.
    memset(buffer, 0, sizeof(buffer));
    int n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check the response code.
    if (strncmp(buffer, "+OK", 3) != 0) {
        printf("Error: %s\n", buffer);
        return EXIT_FAILURE;
    }

    // Send the PASS command.
    memset(buffer, 0, sizeof(buffer));
    sprintf(buffer, "PASS password\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the server.
    memset(buffer, 0, sizeof(buffer));
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check the response code.
    if (strncmp(buffer, "+OK", 3) != 0) {
        printf("Error: %s\n", buffer);
        return EXIT_FAILURE;
    }

    // Send the STAT command.
    memset(buffer, 0, sizeof(buffer));
    sprintf(buffer, "STAT\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the server.
    memset(buffer, 0, sizeof(buffer));
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check the response code.
    if (strncmp(buffer, "+OK", 3) != 0) {
        printf("Error: %s\n", buffer);
        return EXIT_FAILURE;
    }

    // Parse the response.
    int num_messages;
    int total_size;
    sscanf(buffer, "+OK %d %d", &num_messages, &total_size);

    // Print the number of messages and total size.
    printf("Number of messages: %d\n", num_messages);
    printf("Total size: %d bytes\n", total_size);

    // Send the LIST command.
    memset(buffer, 0, sizeof(buffer));
    sprintf(buffer, "LIST\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the server.
    memset(buffer, 0, sizeof(buffer));
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check the response code.
    if (strncmp(buffer, "+OK", 3) != 0) {
        printf("Error: %s\n", buffer);
        return EXIT_FAILURE;
    }

    // Parse the response.
    int i;
    int msg_num;
    int msg_size;
    for (i = 0; i < num_messages; i++) {
        memset(buffer, 0, sizeof(buffer));
        n = recv(sockfd, buffer, sizeof(buffer), 0);
        if (n == -1) {
            perror("recv");
            return EXIT_FAILURE;
        }

        sscanf(buffer, "%d %d", &msg_num, &msg_size);

        printf("Message %d: size %d bytes\n", msg_num, msg_size);
    }

    // Send the QUIT command.
    memset(buffer, 0, sizeof(buffer));
    sprintf(buffer, "QUIT\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the server.
    memset(buffer, 0, sizeof(buffer));
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check the response code.
    if (strncmp(buffer, "+OK", 3) != 0) {
        printf("Error: %s\n", buffer);
        return EXIT_FAILURE;
    }

    // Close the socket.
    close(sockfd);

    return EXIT_SUCCESS;
}