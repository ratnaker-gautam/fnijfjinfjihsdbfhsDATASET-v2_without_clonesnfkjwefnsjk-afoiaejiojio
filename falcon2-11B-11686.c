//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_LINE 1024
#define MAX_CONN 100

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s <server_ip>\n", argv[0]);
        exit(0);
    }
    
    int server_fd, client_fd, new_socket, numbytes;
    struct sockaddr_in server, client, proxy;
    char buffer[MAX_LINE];
    
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr(argv[1]);
    
    proxy.sin_family = AF_INET;
    proxy.sin_port = htons(PORT);
    proxy.sin_addr.s_addr = htonl(INADDR_ANY);
    
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("Error creating socket\n");
        exit(0);
    }
    
    if (bind(server_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        printf("Error on binding\n");
        exit(0);
    }
    
    if (listen(server_fd, MAX_CONN) < 0) {
        printf("Error on listen\n");
        exit(0);
    }
    
    while (1) {
        printf("Waiting for connection...\n");
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client, (socklen_t *)&numbytes)) < 0) {
            printf("Error on accept\n");
            exit(0);
        }
        
        printf("Connected by client (%s, %d)\n", inet_ntoa(client.sin_addr), ntohs(client.sin_port));
        if ((new_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
            printf("Error creating socket\n");
            exit(0);
        }
        
        if (connect(new_socket, (struct sockaddr *)&proxy, sizeof(proxy)) < 0) {
            printf("Error on connecting to server\n");
            exit(0);
        }
        
        if ((numbytes = read(client_fd, buffer, MAX_LINE)) < 0) {
            printf("Error on reading\n");
            exit(0);
        }
        
        printf("Client request: %s\n", buffer);
        if ((numbytes = write(new_socket, buffer, strlen(buffer))) < 0) {
            printf("Error on writing\n");
            exit(0);
        }
        
        if ((numbytes = read(new_socket, buffer, MAX_LINE)) < 0) {
            printf("Error on reading\n");
            exit(0);
        }
        
        printf("Server response: %s\n", buffer);
        if ((numbytes = write(client_fd, buffer, strlen(buffer))) < 0) {
            printf("Error on writing\n");
            exit(0);
        }
        
        close(client_fd);
        close(new_socket);
    }
    
    return 0;
}