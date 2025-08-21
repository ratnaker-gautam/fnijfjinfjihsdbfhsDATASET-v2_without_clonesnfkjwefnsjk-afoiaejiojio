//MISTRAL-7B DATASET v1.0 Category: Simple Web Server ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Create a simple HTML response
void html_response(FILE *response, int status_code, char *content_type, char *body) {
    fprintf(response, "HTTP/1.1 %d OK\r\n", status_code);
    fprintf(response, "Content-Type: %s\r\n", content_type);
    fprintf(response, "Connection: close\r\n");
    fprintf(response, "\r\n");
    fprintf(response, "%s\r\n", body);
}

// Handle incoming requests
void handle_request(int client_fd, char *buffer) {
    char method[8], path[256], protocol[16];
    int content_length;
    FILE *response;

    sscanf(buffer, "%s %s %s", method, path, protocol);

    if (strcmp(method, "GET") == 0) {
        // Serve a simple "Hello World" page
        if (strstr(path, "/hello") != NULL) {
            response = fdopen(client_fd, "w");
            html_response(response, 200, "text/html", "<html><body><h1>Hello World</h1></body></html>");
            fclose(response);
        }
        // Serve a simple text file
        else if (strstr(path, "/textfile.txt") != NULL) {
            FILE *file = fopen("textfile.txt", "r");
            response = fdopen(client_fd, "w");
            while (!feof(file)) {
                fputc(fgetc(file), response);
            }
            fclose(file);
            fclose(response);
        }
        // Default response for unknown requests
        else {
            response = fdopen(client_fd, "w");
            html_response(response, 404, "text/html", "<html><body><h1>Page Not Found</h1></body></html>");
            fclose(response);
        }
    }

    close(client_fd);
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int addrlen;

    // Create a socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Configure the address and port
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address and port
    bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(server_fd, 3);

    printf("Server started on port %d\n", PORT);

    while (1) {
        addrlen = sizeof(client_addr);

        // Accept an incoming connection
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen);

        // Read the request from the client
        read(client_fd, buffer, BUFFER_SIZE);

        // Handle the request
        handle_request(client_fd, buffer);
    }

    return 0;
}