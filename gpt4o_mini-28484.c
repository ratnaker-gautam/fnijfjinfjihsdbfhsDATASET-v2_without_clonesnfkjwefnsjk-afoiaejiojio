//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

const char *square_style = "body { background: blue; width: 100%; height: 100vh; }\n";
const char *circle_style = "body { background: red; border-radius: 50%; width: 100vw; height: 100vh; }\n";
const char *triangle_style = "body { background: green; width: 0; height: 0; border-left: 100vw solid transparent; border-right: 100vw solid transparent; border-bottom: 100vh solid rgba(0, 0, 0, 0.5); }\n";

void send_response(int new_socket, const char *style) {
    char response[1024];
    snprintf(response, sizeof(response),
             "HTTP/1.1 200 OK\r\n"
             "Content-Type: text/css\r\n"
             "Content-Length: %lu\r\n"
             "\r\n"
             "%s",
             strlen(style), style);
    send(new_socket, response, strlen(response), 0);
}

void handle_client(int new_socket) {
    char buffer[1024];
    read(new_socket, buffer, sizeof(buffer) - 1);
    char *req = strtok(buffer, " ");
    char *shape = strtok(NULL, " "); // Get the shape from the request
    printf("Shape requested: %s\n", shape);

    // Determine the response based on the requested shape
    if (strstr(shape, "square") != NULL) {
        send_response(new_socket, square_style);
    } else if (strstr(shape, "circle") != NULL) {
        send_response(new_socket, circle_style);
    } else if (strstr(shape, "triangle") != NULL) {
        send_response(new_socket, triangle_style);
    } else {
        const char *error_style = "body { background: black; color: white; font-family: Arial; }\n";
        send_response(new_socket, error_style);
    }

    close(new_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create file descriptor for socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d\n", PORT);

    while (1) {
        // Accept new connections
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Handle the client request
        handle_client(new_socket);
    }

    return 0;
}