//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

// The noble quest of retrieving scrolls via the mystical POP3 protocol
#define SERVER "pop3.example.com"
#define PORT 110
#define BUFFER_SIZE 1024

void nobleGreetings() {
    printf("Hark! A noble quest to fetch the scrolls of wisdom from the server hath begun!\n");
}

int main() {
    nobleGreetings();

    // The charmed sockets for communication
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    
    // Creating the socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Alas! The socket could not be created.");
        exit(EXIT_FAILURE);
    }

    // Setting the noble server's address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    
    // Converting the address of the noble domain to binary form
    if (inet_pton(AF_INET, SERVER, &server_addr.sin_addr) <= 0) {
        perror("Prithee! The address conversion failed.");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Connecting to the noble server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("By my troth, the connection hath failed!");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Receive greeting from the server
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);

    // Sending credentials to the server
    const char *username = "nobleKnight";
    const char *password = "enchantedPassword";

    sprintf(buffer, "USER %s\r\n", username);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);

    sprintf(buffer, "PASS %s\r\n", password);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);

    // Commencing the quest for scrolls (email messages)
    sprintf(buffer, "LIST\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);

    // Fetching each scroll (message) by its index
    sprintf(buffer, "RETR 1\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("The first scroll's content:\n%s", buffer);

    // Request to delete the scroll after frolicking through it
    sprintf(buffer, "DELE 1\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);

    // The honorable disconnection from the server
    sprintf(buffer, "QUIT\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);

    // Clean up after a grand adventure
    close(sockfd);
    printf("The noble quest hath concluded! Farewell!\n");

    return 0;
}