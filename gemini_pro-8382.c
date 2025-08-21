//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netinet/in.h>

#define PORT 21

void send_command(int sockfd, char *command) {
    write(sockfd, command, strlen(command));
    write(sockfd, "\r\n", 2);
}

int main() {
    int sockfd;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        exit(1);
    }

    // Read the welcome message from the server
    read(sockfd, buffer, sizeof(buffer));
    printf("%s", buffer);

    // Log in to the server
    send_command(sockfd, "USER anonymous");
    read(sockfd, buffer, sizeof(buffer));
    printf("%s", buffer);
    send_command(sockfd, "PASS example@example.com");
    read(sockfd, buffer, sizeof(buffer));
    printf("%s", buffer);

    // List the files in the current directory
    send_command(sockfd, "LIST");
    while (read(sockfd, buffer, sizeof(buffer)) > 0) {
        printf("%s", buffer);
    }

    // Close the connection to the server
    close(sockfd);

    return 0;
}