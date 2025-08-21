//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: calm
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define MAX_MSG_SIZE 1024

void ftp_connect(const char* server_ip, int server_port) {
    int sockfd, valread;
    struct sockaddr_in serv_addr;
    char buffer[MAX_MSG_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        return;
    }

    // Set up server address structure
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(server_port);
    serv_addr.sin_addr.s_addr = inet_addr(server_ip);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        return;
    }

    // Send username
    printf("Username: ");
    fgets(buffer, MAX_MSG_SIZE, stdin);

    // Send password
    printf("Password: ");
    fgets(buffer, MAX_MSG_SIZE, stdin);

    // Send commands to server
    while (1) {
        printf("> ");
        fgets(buffer, MAX_MSG_SIZE, stdin);
        if (strcmp(buffer, "quit") == 0) {
            break;
        }
        if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
            printf("Error sending command to server\n");
            return;
        }

        valread = recv(sockfd, buffer, MAX_MSG_SIZE, 0);
        if (valread < 0) {
            printf("Error receiving response from server\n");
            return;
        }
        printf("%s", buffer);
    }

    // Close socket
    close(sockfd);
}

int main() {
    ftp_connect("example.com", PORT);
    return 0;
}