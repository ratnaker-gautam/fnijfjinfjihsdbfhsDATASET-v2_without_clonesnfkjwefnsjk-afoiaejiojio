//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define TRUE 1
#define FALSE 0
#define PORT 21
#define BUFFER_SIZE 512

struct sockaddr_in server_addr;
int sockfd;
int status;
char buffer[BUFFER_SIZE];

void main() {
    int i;
    char *cmd = "ls -l";
    char *ptr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to server
    status = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (status == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Send command
    send(sockfd, cmd, strlen(cmd), 0);

    // Receive response
    while (1) {
        bzero(buffer, BUFFER_SIZE);
        status = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (status <= 0) {
            break;
        }
        printf("%s", buffer);
    }

    // Close socket
    close(sockfd);
}