//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER "localhost"
#define PORT 25
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buffer[BUFFER_SIZE];
    char recv_buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to %s on port %d\n", SERVER, PORT);

    sprintf(send_buffer, "HELO %s\r\n", argv[1]);
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    n = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
    if (n < 0) {
        printf("Error receiving from server\n");
        exit(1);
    }

    printf("Received: %s", recv_buffer);

    close(sockfd);

    return 0;
}