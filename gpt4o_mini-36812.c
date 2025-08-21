//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define POP3_SERVER "pop.your-email-provider.com" // Change this to your POP3 server
#define POP3_PORT 110
#define BUFFER_SIZE 1024

void close_connection(int sockfd) {
    close(sockfd);
    printf("Connection closed gracefully.\n");
}

void error_handling(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void receive_message(int sockfd) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    if(recv(sockfd, buffer, BUFFER_SIZE - 1, 0) <= 0) {
        error_handling("Error receiving message.");
    }

    printf("Server: %s\n", buffer);
}

void send_command(int sockfd, const char *command) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    strcpy(buffer, command);
    strcat(buffer, "\r\n");

    if(send(sockfd, buffer, strlen(buffer), 0) == -1) {
        error_handling("Error sending command.");
    }

    printf("Sent: %s", command);
    receive_message(sockfd);
}

void list_messages(int sockfd) {
    send_command(sockfd, "LIST");
}

void retrieve_message(int sockfd, int msg_num) {
    char command[BUFFER_SIZE];
    sprintf(command, "RETR %d", msg_num);
    send_command(sockfd, command);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0) {
        error_handling("Socket creation failed.");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    
    // Convert the server address from text to binary
    if(inet_pton(AF_INET, POP3_SERVER, &server_addr.sin_addr) <= 0) {
        error_handling("Invalid address.");
    }
    
    if(connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("Connection to the server failed.");
    }

    receive_message(sockfd); // Get server greeting

    // Authenticate - You should implement your authentication method!
    send_command(sockfd, "USER your-username"); // Put your username here
    send_command(sockfd, "PASS your-password"); // Put your password here

    list_messages(sockfd); // List messages available on the server

    // Retrieve first message (modify this as necessary)
    retrieve_message(sockfd, 1);

    // Clean up
    send_command(sockfd, "QUIT"); // Close the session
    close_connection(sockfd); // Close the socket

    return 0;
}