//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: paranoid
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

#define MAX_BUFF_SIZE 1024

int main() {
    // Create a socket
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        return 1;
    }

    // Prepare the target address
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(80);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect failed");
        return 1;
    }

    // Send a ping
    char buff[MAX_BUFF_SIZE];
    sprintf(buff, "GET / HTTP/1.1\r\nHost: localhost\r\n\r\n");
    if (send(sockfd, buff, strlen(buff), 0) < 0) {
        perror("send failed");
        return 1;
    }

    // Receive the response
    char response[MAX_BUFF_SIZE];
    int response_len = recv(sockfd, response, sizeof(response), 0);
    if (response_len < 0) {
        perror("recv failed");
        return 1;
    }

    // Print the response
    printf("Response: %s\n", response);

    // Close the socket
    close(sockfd);

    return 0;
}