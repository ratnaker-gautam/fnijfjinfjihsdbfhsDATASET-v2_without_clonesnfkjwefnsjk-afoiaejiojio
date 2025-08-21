//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: complete
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 1025
#define MAXLINE 1024

int main() {
    int serverSocket, clientSocket, n;
    struct sockaddr_in serverAddress, clientAddress;
    char buffer[MAXLINE];
    char *hostName = "localhost";

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == -1) {
        perror("Error opening socket");
        exit(1);
    }

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = inet_addr(hostName);
    serverAddress.sin_port = htons(PORT);

    if (bind(serverSocket, (struct sockaddr *) &serverAddress, sizeof(serverAddress)) == -1) {
        perror("Error on binding");
        exit(1);
    }

    listen(serverSocket, 5);

    clientSocket = accept(serverSocket, (struct sockaddr *) &clientAddress, (socklen_t*)&n);
    if (clientSocket == -1) {
        perror("Error on accept");
        exit(1);
    }

    printf("Connected to client\n");
    fgets(buffer, MAXLINE, stdin);
    strcpy(buffer, "Email: ");
    send(clientSocket, buffer, strlen(buffer), 0);

    printf("Sending email...\n");
    strcpy(buffer, "Subject: Test Email\n\n");
    send(clientSocket, buffer, strlen(buffer), 0);

    printf("Receiving email...\n");
    fgets(buffer, MAXLINE, stdin);
    strcpy(buffer, "From: test@example.com\n\n");
    send(clientSocket, buffer, strlen(buffer), 0);

    strcpy(buffer, "Message: This is a test email.\n");
    send(clientSocket, buffer, strlen(buffer), 0);

    printf("Email sent successfully\n");

    close(clientSocket);
    close(serverSocket);

    return 0;
}