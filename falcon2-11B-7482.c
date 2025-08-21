//Falcon2-11B DATASET v1.0 Category: Building a IMAP Client ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/time.h>
#include <errno.h>
#include <netinet/in.h>

#define SERVER_ADDRESS "imap.example.com"
#define PORT 143
#define BUFF_SIZE 1024

// Recursive function to fetch the list of messages in the inbox
void fetchMessages(int sockfd) {
    // Send the command to fetch the list of messages
    send(sockfd, "LIST\r\n", 6, 0);
    
    // Read the response from the server
    char buf[BUFF_SIZE];
    recv(sockfd, buf, BUFF_SIZE, 0);

    // Print the list of messages
    printf("List of messages in the INBOX folder:\n");
    printf("%s", buf);
    
    // Recursively call this function for each message in the list
    char *split_str = strtok(buf, "\n");
    while (split_str!= NULL) {
        if (strstr(split_str, "MESSAGES")) {
            split_str = strtok(NULL, "\n");
            fetchMessages(sockfd);
        }
        split_str = strtok(NULL, "\n");
    }
}

// Main function to establish the connection and fetch the messages
int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Create a struct for the server address
    struct sockaddr_in servaddr;
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr(SERVER_ADDRESS);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    // Call the function to fetch the messages
    fetchMessages(sockfd);

    // Close the socket
    close(sockfd);

    return 0;
}