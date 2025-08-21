//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: systematic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<fcntl.h>
#include<errno.h>

#define PORT 8080
#define MAX_REQUEST_SIZE 1024
#define MAX_RESPONSE_SIZE 1024

char *send_request(int sockfd, char *request) {
    send(sockfd, request, strlen(request), 0);
    char buffer[MAX_RESPONSE_SIZE];
    memset(buffer, 0, MAX_RESPONSE_SIZE);
    int bytes_received = recv(sockfd, buffer, MAX_RESPONSE_SIZE, 0);
    return buffer;
}

void handle_request(char *request, int client_socket) {
    char *ptr = strtok(request, " ");
    if(ptr == NULL) return;
    char *method = ptr;
    ptr = strtok(NULL, " ");
    if(ptr == NULL) return;
    char *resource = ptr;
    char *version = "HTTP/1.1\r\n";
    send(client_socket, version, strlen(version), 0);
    char *response = send_request(client_socket, resource);
    send(client_socket, response, strlen(response), 0);
}

void handle_client(int client_socket) {
    char buffer[MAX_REQUEST_SIZE];
    memset(buffer, 0, MAX_REQUEST_SIZE);
    int bytes_received = recv(client_socket, buffer, MAX_REQUEST_SIZE, 0);
    if(bytes_received <= 0) {
        close(client_socket);
        return;
    }
    handle_request(buffer, client_socket);
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if(server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if(bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }
    if(listen(server_socket, 5) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }
    while(1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if(client_socket == -1) {
            printf("Error accepting connection\n");
            exit(1);
        }
        printf("New connection accepted\n");
        handle_client(client_socket);
        close(client_socket);
    }
    return 0;
}