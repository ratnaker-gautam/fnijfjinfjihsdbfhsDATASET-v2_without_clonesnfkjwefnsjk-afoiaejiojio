//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void respond_to_client(int client_socket);
void handle_request(const char *request, int client_socket);
void error(const char *msg);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    
    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Oops! Can't create a socket. Time to cry!");
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Binding fairy is angry! Binding failed.");
    }

    // Listen
    listen(server_socket, 5);
    printf("Hey there! I am your silly proxy server, listening on port %d... Bring it on!\n", PORT);
    
    // Accept and incoming connection
    while (1) {
        printf("Waiting for an incoming connection...\n");
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        
        if (client_socket < 0) {
            error("Oops! Can't accept the client. Too many clients at the party!");
        }

        printf("Hooray! Accepted a connection, let the games begin!\n");
        respond_to_client(client_socket);
        close(client_socket);
        printf("Connection closed. Time for a quick snack!\n");
    }

    close(server_socket);
    return 0;
}

void respond_to_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));
    
    // Read request
    int bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        error("Oops! Reading went wrong! Did the client forget to talk?");
    }

    printf("Received request:\n%s\n", buffer);
    
    // Handle request like a boss
    handle_request(buffer, client_socket);
}

void handle_request(const char *request, int client_socket) {
    // Check if it's an HTTP request
    if (strstr(request, "GET") != NULL) {
        printf("Looks like we got a GET request! Noted!\n");

        // Here comes the magic! Pretend to fetch the content
        const char *response_header = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n";
        const char *response_body = "<html><body><h1>Proxy Server says Hi!</h1><p>You are using a simple HTTP proxy.</p></body></html>";
        
        // Send the response
        send(client_socket, response_header, strlen(response_header), 0);
        send(client_socket, response_body, strlen(response_body), 0);
        
        printf("Sent a delightful response to the poor client!\n");
    } else {
        printf("Oops! Non-GET request detected! Time to unleash a sarcastic response...\n");
        const char *error_response = "HTTP/1.1 405 Method Not Allowed\r\n\r\n<h1>Oh no! Only GET requests allowed!</h1>";
        send(client_socket, error_response, strlen(error_response), 0);
    }
}

void error(const char *msg) {
    perror(msg);
    exit(1);
}