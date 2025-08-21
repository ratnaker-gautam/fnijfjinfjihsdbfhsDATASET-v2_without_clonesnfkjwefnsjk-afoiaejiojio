//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: Romeo and Juliet
// Romeo and Juliet, a Firewall Tale

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <signal.h>
#include <fcntl.h>
#include <unistd.h>

// Romeo and Juliet's houses (server and client addresses)
#define ROMEO_PORT 8080
#define ROMEO_ADDR "127.0.0.1"
#define JULIET_PORT 8081
#define JULIET_ADDR "127.0.0.2"

// The forbidden words, for Juliet's parents (firewall rules)
char *forbidden_words[] = {
    "love",
    "banished",
    "Montague",
    "Capulet",
    "death"
};

// Romeo's function to send messages to Juliet (server)
void romeo_send(char *message) {
    int sockfd;
    struct sockaddr_in serv_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Romeo: socket() error");
        exit(1);
    }

    // Set server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(ROMEO_PORT);
    serv_addr.sin_addr.s_addr = inet_addr(ROMEO_ADDR);

    // Connect to Juliet
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Romeo: connect() error");
        exit(1);
    }

    // Send message
    if (write(sockfd, message, strlen(message)) < 0) {
        perror("Romeo: write() error");
        exit(1);
    }

    // Close socket
    close(sockfd);
}

// Juliet's function to handle messages from Romeo (server)
void juliet_receive(void) {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Juliet: socket() error");
        exit(1);
    }

    // Set server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(JULIET_PORT);
    serv_addr.sin_addr.s_addr = inet_addr(JULIET_ADDR);

    // Bind socket
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Juliet: bind() error");
        exit(1);
    }

    // Listen for Romeo
    if (listen(sockfd, 5) < 0) {
        perror("Juliet: listen() error");
        exit(1);
    }

    // Accept Romeo's connection
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
        perror("Juliet: accept() error");
        exit(1);
    }

    // Handle Romeo's messages
    while (1) {
        memset(buffer, 0, sizeof(buffer));

        // Read message
        if (read(newsockfd, buffer, sizeof(buffer)) < 0) {
            perror("Juliet: read() error");
            continue;
        }

        // Check for forbidden words
        int forbidden = 0;
        for (int i = 0; i < sizeof(forbidden_words) / sizeof(char *); i++) {
            if (strstr(buffer, forbidden_words[i]) != NULL) {
                forbidden = 1;
                break;
            }
        }

        // If forbidden word, drop message
        if (forbidden) {
            printf("Juliet: Forbidden word detected, message dropped.\n");
            continue;
        }

        // If not forbidden, print message
        printf("Juliet: Received message from Romeo: %s\n", buffer);
    }

    // Close sockets
    close(newsockfd);
    close(sockfd);
}

int main() {
    // Start Juliet's server (firewall)
    pid_t juliet_pid = fork();
    if (juliet_pid == 0) {
        juliet_receive();
        exit(0);
    }

    // Start Romeo's client
    while (1) {
        char message[256];

        // Get message from user
        printf("Romeo: Enter message (or 'exit' to quit): ");
        fgets(message, sizeof(message), stdin);

        // Quit if user enters "exit"
        if (strcmp(message, "exit\n") == 0) {
            break;
        }

        // Send message to Juliet
        romeo_send(message);
        printf("Romeo: Message sent to Juliet.\n");
    }

    // Wait for Juliet's server to finish
    waitpid(juliet_pid, NULL, 0);

    return 0;
}