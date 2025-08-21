//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 25
#define BUF_SIZE 1024

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <email-address>\n", argv[0]);
        return 1;
    }
    
    char* email = argv[1];
    char buf[BUF_SIZE];
    int socket_fd, n;
    
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("Error creating socket");
        return 1;
    }
    
    struct sockaddr_in server_addr;
    bzero(&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    
    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        perror("Error converting address");
        return 1;
    }
    
    if (connect(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error connecting to server");
        return 1;
    }
    
    sprintf(buf, "HELO localhost\r\n");
    n = write(socket_fd, buf, strlen(buf));
    if (n == -1) {
        perror("Error writing to socket");
        return 1;
    }
    
    sprintf(buf, "MAIL FROM:<%s>\r\n", email);
    n = write(socket_fd, buf, strlen(buf));
    if (n == -1) {
        perror("Error writing to socket");
        return 1;
    }
    
    sprintf(buf, "RCPT TO:<%s>\r\n", email);
    n = write(socket_fd, buf, strlen(buf));
    if (n == -1) {
        perror("Error writing to socket");
        return 1;
    }
    
    sprintf(buf, "DATA\r\n");
    n = write(socket_fd, buf, strlen(buf));
    if (n == -1) {
        perror("Error writing to socket");
        return 1;
    }
    
    sprintf(buf, "\r\n.\r\n");
    n = write(socket_fd, buf, strlen(buf));
    if (n == -1) {
        perror("Error writing to socket");
        return 1;
    }
    
    sprintf(buf, "QUIT\r\n");
    n = write(socket_fd, buf, strlen(buf));
    if (n == -1) {
        perror("Error writing to socket");
        return 1;
    }
    
    close(socket_fd);
    
    return 0;
}