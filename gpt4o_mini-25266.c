//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 21
#define BUFFER_SIZE 1024

void romeo_connect(int sockfd) {
    char *welcome_message = "Oh fair Juliet, let us connect, sweet muse!\n";
    send(sockfd, welcome_message, strlen(welcome_message), 0);
}

void send_message(int sockfd) {
    char buffer[BUFFER_SIZE];

    snprintf(buffer, sizeof(buffer), "Dearest Juliet, I long for thy response.\n");
    send(sockfd, buffer, strlen(buffer), 0);
}

void receive_message(int sockfd) {
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Juliet's response: %s", buffer);
}

void romeo_disconnect(int sockfd) {
    char *farewell_message = "Until we meet again, my love.\n";
    send(sockfd, farewell_message, strlen(farewell_message), 0);
    close(sockfd);
}

void juliet_receive(int sockfd) {
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Romeo's declaration: %s", buffer);
    
    char *reply = "Oh Romeo, my heart beats for thee.\n";
    send(sockfd, reply, strlen(reply), 0);
}

void juliet_connect(int sockfd) {
    char *connection_message = "Juliet here! The stars align!\n";
    send(sockfd, connection_message, strlen(connection_message), 0);
}

int main() {
    struct sockaddr_in server_addr;
    int sockfd;

    // Romeo sets out on his journey to Juliet
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Romeo: Unable to create socket.");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(PORT);

    // Romeo attempts to connect to Juliet
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Romeo: Connection failed.");
        exit(EXIT_FAILURE);
    }

    romeo_connect(sockfd);
    send_message(sockfd);
  
    // Juliet receives Romeo's declaration
    juliet_receive(sockfd);
    
    // Juliet connects and responds to Romeo
    juliet_connect(sockfd);
    
    // Romeo waits for Juliet's message
    receive_message(sockfd);
    
    // Romeo bids farewell
    romeo_disconnect(sockfd);

    return 0;
}