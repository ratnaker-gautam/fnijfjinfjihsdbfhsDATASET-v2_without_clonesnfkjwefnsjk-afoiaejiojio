//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <path>\n", argv[0]);
        return 1;
    }
    
    int server_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    int addr_len = sizeof(cli_addr);
    
    char buffer[1024];
    
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Error creating socket");
        exit(1);
    }
    
    memset((char *)&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);
    
    if (bind(server_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding");
        exit(1);
    }
    
    if (listen(server_fd, 3) < 0) {
        perror("Error listening");
        exit(1);
    }
    
    while (1) {
        conn_fd = accept(server_fd, (struct sockaddr *)&cli_addr, &addr_len);
        if (conn_fd < 0) {
            perror("Error accepting connection");
            exit(1);
        }
        
        printf("Connected by client with address: %s\n", inet_ntoa(cli_addr.sin_addr));
        
        while (1) {
            memset(buffer, 0, sizeof(buffer));
            if (recv(conn_fd, buffer, sizeof(buffer), 0) < 0) {
                perror("Error receiving from client");
                exit(1);
            }
            printf("Received message: %s\n", buffer);
            
            memset(buffer, 0, sizeof(buffer));
            sprintf(buffer, "Message received from server\n");
            if (send(conn_fd, buffer, strlen(buffer), 0) < 0) {
                perror("Error sending to client");
                exit(1);
            }
        }
    }
    
    return 0;
}