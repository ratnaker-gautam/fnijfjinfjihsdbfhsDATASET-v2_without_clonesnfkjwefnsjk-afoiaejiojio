//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>

#define MAXLINE 1024
#define PORT "1234"

void send_message(int sockfd, char* message) {
    if (write(sockfd, message, strlen(message)) < 0) {
        printf("Error sending message\n");
    } else {
        printf("Message sent successfully\n");
    }
}

void receive_message(int sockfd) {
    char buffer[MAXLINE];
    int len = read(sockfd, buffer, MAXLINE);
    if (len < 0) {
        printf("Error reading message\n");
    } else {
        printf("Received message: %s\n", buffer);
    }
}

int main() {
    int sockfd, portno;
    struct sockaddr_in serveraddr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket\n");
        exit(EXIT_FAILURE);
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(atoi(PORT));

    if (inet_pton(AF_INET, "127.0.0.1", &serveraddr.sin_addr) <= 0) {
        perror("Invalid address/port\n");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("Error connecting\n");
        exit(EXIT_FAILURE);
    }

    printf("Enter your message: ");
    char message[MAXLINE];
    fgets(message, MAXLINE, stdin);

    send_message(sockfd, message);

    receive_message(sockfd);

    close(sockfd);

    return 0;
}