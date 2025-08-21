//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 2048
#define HTTP_OK "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n"
#define HTTP_NOT_FOUND "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n"

void handle_client(int client_sock) {
    char buffer[BUF_SIZE];
    read(client_sock, buffer, sizeof(buffer));
    printf("Received request:\n%s\n", buffer);

    char *response_body;
    
    if (strstr(buffer, "GET / HTTP/1.1") != NULL) {
        response_body = "<html><body><h1>Welcome to the C Simple Web Server!</h1><p>This is a simple response.</p></body></html>";
        write(client_sock, HTTP_OK, strlen(HTTP_OK));
        write(client_sock, response_body, strlen(response_body));
    } else {
        response_body = "<html><body><h1>404 Not Found</h1></body></html>";
        write(client_sock, HTTP_NOT_FOUND, strlen(HTTP_NOT_FOUND));
        write(client_sock, response_body, strlen(response_body));
    }
    
    close(client_sock);
}

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_sock);
        exit(EXIT_FAILURE);
    }

    if (listen(server_sock, 10) < 0) {
        perror("Listen failed");
        close(server_sock);
        exit(EXIT_FAILURE);
    }

    printf("Server running on http://127.0.0.1:%d\n", PORT);
    
    while (1) {
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &addr_len);
        if (client_sock < 0) {
            perror("Client accept failed");
            continue;
        }
        
        handle_client(client_sock);
    }

    close(server_sock);
    return 0;
}