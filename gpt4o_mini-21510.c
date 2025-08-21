//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: Cryptic
#include <stdio.h>   
#include <stdlib.h>  
#include <string.h>  
#include <unistd.h>  
#include <arpa/inet.h> 
#include <sys/types.h>  
#include <sys/socket.h>  
#include <pthread.h>  
#define PORT 8080  
#define BACKLOG 10  
#define BUF_SIZE 1024  

void *handle_client(void *arg);  
void send_response(int client_socket);  

int main() {  
    int server_socket, client_socket;  
    struct sockaddr_in server_addr, client_addr;  
    socklen_t client_addr_len = sizeof(client_addr);  

    server_socket = socket(AF_INET, SOCK_STREAM, 0);  
    if (server_socket < 0) {  
        perror("Socket creation failed");  
        exit(EXIT_FAILURE);  
    }  

    server_addr.sin_family = AF_INET;  
    server_addr.sin_addr.s_addr = INADDR_ANY;  
    server_addr.sin_port = htons(PORT);  

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {  
        perror("Bind failed");  
        close(server_socket);  
        exit(EXIT_FAILURE);  
    }  

    if (listen(server_socket, BACKLOG) < 0) {  
        perror("Listen failed");  
        close(server_socket);  
        exit(EXIT_FAILURE);  
    }  

    printf("Server is running on port %d...\n", PORT);  

    while (1) {  
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);  
        if (client_socket < 0) {  
            perror("Accept failed");  
            continue;  
        }  
        pthread_t thread_id;  
        pthread_create(&thread_id, NULL, handle_client, (void *)(intptr_t)client_socket);  
        pthread_detach(thread_id);  
    }  

    close(server_socket);  
    return 0;  
}  

void *handle_client(void *arg) {  
    int client_socket = (intptr_t)arg;  
    char buffer[BUF_SIZE];  
    read(client_socket, buffer, sizeof(buffer));  
    printf("Request:\n%s\n", buffer);  
    send_response(client_socket);  
    close(client_socket);  
    return NULL;  
}  

void send_response(int client_socket) {  
    char *header = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n";  
    char *body = "<html><body><h1>Hello, World!</h1></body></html>";  
    write(client_socket, header, strlen(header));  
    write(client_socket, body, strlen(body));  
}