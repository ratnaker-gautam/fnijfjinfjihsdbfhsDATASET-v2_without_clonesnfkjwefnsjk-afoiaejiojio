//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_MESSAGE_LEN 1024
#define MAX_HOST_LEN 128

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[MAX_MESSAGE_LEN], hostname[MAX_HOST_LEN];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(25);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        fprintf(stderr, "ERROR, cannot resolve server address\n");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(EXIT_FAILURE);
    }

    printf("Enter the message to send: ");
    fgets(buffer, MAX_MESSAGE_LEN, stdin);

    n = strlen(buffer);
    if (n > MAX_MESSAGE_LEN) {
        printf("Message too long!\n");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, buffer, n, 0) < 0) {
        perror("ERROR sending data");
        exit(EXIT_FAILURE);
    }

    printf("Message sent successfully!\n");

    close(sockfd);

    return 0;
}