//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 110
#define BUFFER_SIZE 512

void display_banner() {
    printf("***************************************\n");
    printf("*          POP3 Client v1.0           *\n");
    printf("*       A Medieval Mail Retriever      *\n");
    printf("***************************************\n");
}

void knights_alert() {
    printf("Hear ye! Hear ye! A new message hath arrived!\n");
}

void summon_pop3_server(const char *server_address) {
    int sockfd;
    struct sockaddr_in server;

    // We set the realm of communication
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Alas! Unable to create a socket.");
        exit(EXIT_FAILURE);
    }

    // Prepare the structure of the server realm
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, server_address, &server.sin_addr);

    // We seek the server's domain
    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Alas! Failed to connect to the realm of the server.");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer); // Hear the server's greeting

    // Pull messages from the inbox
    char command[100];
    while (1) {
        printf("Enter thy command (USER, PASS, LIST, RETR, QUIT): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove newline

        // Send command to the server
        send(sockfd, command, strlen(command), 0);
        recv(sockfd, buffer, sizeof(buffer), 0);
        printf("%s", buffer);

        // If requesting to retrieve messages
        if (strncmp(command, "RETR", 4) == 0) {
            knights_alert();
            printf("Fetching thy message...\n");
            recv(sockfd, buffer, sizeof(buffer), 0);
            printf("%s", buffer);
        }

        // If exiting, bid farewell
        if (strncmp(command, "QUIT", 4) == 0) {
            printf("Farewell, until we meet again!\n");
            break;
        }
    }

    close(sockfd); // Close the realm of communication
}

int main() {
    display_banner();
    
    const char *pop3_server_address = "127.0.0.1"; // Replace with your server's realm
    summon_pop3_server(pop3_server_address);

    return 0;
}