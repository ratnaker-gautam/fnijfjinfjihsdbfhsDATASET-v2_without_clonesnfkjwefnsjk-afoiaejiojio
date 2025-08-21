//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 110
#define BUFFER_SIZE 1024

void connect_to_pop3_server(const char *server, int *sockfd) {
    struct sockaddr_in server_addr;
    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    
    if (*sockfd < 0) {
        perror("Alas! The socket creation hath faltered!");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(server);

    if (connect(*sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Oh woe! The connection to the server is lost!");
        close(*sockfd);
        exit(EXIT_FAILURE);
    }

    char recv_buffer[BUFFER_SIZE];
    recv(sockfd, recv_buffer, sizeof(recv_buffer), 0);
    printf("Server: %s", recv_buffer);
}

void send_command(int sockfd, const char *command) {
    send(sockfd, command, strlen(command), 0);
    
    char recv_buffer[BUFFER_SIZE];
    recv(sockfd, recv_buffer, sizeof(recv_buffer), 0);
    printf("Server: %s", recv_buffer);
}

void fetch_mails(int sockfd) {
    send_command(sockfd, "USER romeo\r\n");
    send_command(sockfd, "PASS juliet\r\n");
    send_command(sockfd, "LIST\r\n");

    printf("Oh, what light through yonder email breaks!\n");
    send_command(sockfd, "RETR 1\r\n"); // Retrieving the first email
    send_command(sockfd, "QUIT\r\n");
}

int main() {
    int sockfd;
    const char *server = "pop.your-email.com"; // Replace with POP3 server
   
    connect_to_pop3_server(server, &sockfd);
    fetch_mails(sockfd);
  
    close(sockfd);
    return 0;
}