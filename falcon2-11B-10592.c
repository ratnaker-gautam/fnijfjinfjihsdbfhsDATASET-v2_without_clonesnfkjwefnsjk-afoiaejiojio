//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char recv_buf[256];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        return 1;
    }

    // Set up the address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(110); // Port number for POP3 server
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Localhost

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        return 1;
    }

    printf("Connected to POP3 server.\n");

    // Send username and password
    strcpy(recv_buf, "USER username\r\n");
    send(sockfd, recv_buf, strlen(recv_buf), 0);
    printf("Sending username: %s\n", recv_buf);

    strcpy(recv_buf, "PASS password\r\n");
    send(sockfd, recv_buf, strlen(recv_buf), 0);
    printf("Sending password: %s\n", recv_buf);

    // Get the list of messages
    n = recv(sockfd, recv_buf, sizeof(recv_buf), 0);
    printf("Received message list: %s\n", recv_buf);

    // Get the content of a specific message
    strcpy(recv_buf, "RETR 1\r\n");
    send(sockfd, recv_buf, strlen(recv_buf), 0);
    n = recv(sockfd, recv_buf, sizeof(recv_buf), 0);
    printf("Received message content: %s\n", recv_buf);

    // Close the connection
    close(sockfd);

    return 0;
}