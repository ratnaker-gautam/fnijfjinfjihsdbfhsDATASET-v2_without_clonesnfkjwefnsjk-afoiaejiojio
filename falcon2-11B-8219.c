//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: cheerful
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char message[100];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(25); // SMTP port
    serv_addr.sin_addr.s_addr = inet_addr("localhost"); // Change this to your server's IP address

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    printf("Type your message (blank to quit): ");
    fgets(message, 100, stdin);
    if (strcmp(message, "") == 0) {
        close(sockfd);
        return 0;
    }

    n = send(sockfd, message, strlen(message), 0);
    if (n < 0) {
        perror("ERROR sending message");
        exit(1);
    }

    if (n!= strlen(message)) {
        perror("ERROR sending message");
        exit(1);
    }

    n = recv(sockfd, message, 100, 0);
    if (n < 0) {
        perror("ERROR receiving message");
        exit(1);
    }

    printf("%s\n", message);

    close(sockfd);

    return 0;
}