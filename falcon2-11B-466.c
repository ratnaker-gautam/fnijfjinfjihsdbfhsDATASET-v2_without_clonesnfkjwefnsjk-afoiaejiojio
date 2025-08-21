//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

// Define the SMTP client function
int smtp_client(char *host, int port, char *msg) {
    int sockfd, status;
    struct sockaddr_in server_addr;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        return -1;
    }

    // Prepare the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, host, &server_addr.sin_addr) <= 0) {
        perror("ERROR with address");
        return -1;
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR connecting");
        return -1;
    }

    // Send the message
    status = send(sockfd, msg, strlen(msg), 0);
    if (status < 0) {
        perror("ERROR sending message");
        return -1;
    }

    // Close the socket
    close(sockfd);

    return 0;
}

int main() {
    char host[] = "smtp.example.com";
    int port = 25;
    char msg[] = "Subject: Test Message\n\nThis is a test message.";

    if (smtp_client(host, port, msg) < 0) {
        perror("ERROR");
        return 1;
    }

    printf("Message sent successfully!\n");
    return 0;
}