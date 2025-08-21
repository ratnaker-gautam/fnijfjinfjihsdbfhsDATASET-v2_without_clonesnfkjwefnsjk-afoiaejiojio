//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define MAX_MSG_LEN 1024

int main() {
    int sockfd, portno;
    struct sockaddr_in serv_addr;
    char buffer[MAX_MSG_LEN], message[MAX_MSG_LEN], msg_to_send[MAX_MSG_LEN];
    int n;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address struct
    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = htons(PORT);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = portno;
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Get the message from the user
    printf("Enter your message: ");
    fgets(message, MAX_MSG_LEN, stdin);
    message[strcspn(message, "\n")] = '\0';
    strcpy(msg_to_send, message);

    // Send the message to the server
    n = send(sockfd, msg_to_send, strlen(msg_to_send), 0);
    if (n < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    bzero(buffer, MAX_MSG_LEN);
    n = recv(sockfd, buffer, MAX_MSG_LEN, 0);
    if (n < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    // Print the response from the server
    printf("Server response: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}