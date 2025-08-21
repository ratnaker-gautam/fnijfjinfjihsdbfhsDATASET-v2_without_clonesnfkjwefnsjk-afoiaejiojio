//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Customizable configuration
#define DEFAULT_PORT 8080
#define DEFAULT_ROOT "./public"
#define DEFAULT_INDEX "index.html"
#define DEFAULT_404 "404.html"
#define DEFAULT_BUFFER_SIZE 1024

// Function prototypes
int create_server_socket(int port);
void process_request(int client_socket, char *root, char *index, char *not_found);

int main(int argc, char **argv) {
    // Parse command-line arguments
    int port = DEFAULT_PORT;
    char *root = DEFAULT_ROOT;
    char *index = DEFAULT_INDEX;
    char *not_found = DEFAULT_404;
    int opt;
    while ((opt = getopt(argc, argv, "p:r:i:nf:")) != -1) {
        switch (opt) {
            case 'p':
                port = atoi(optarg);
                break;
            case 'r':
                root = optarg;
                break;
            case 'i':
                index = optarg;
                break;
            case 'n':
                not_found = optarg;
                break;
            default:
                fprintf(stderr, "Usage: %s [-p port] [-r root] [-i index] [-n not_found]\n", argv[0]);
                exit(EXIT_FAILURE);
        }
    }

    // Create the server socket
    int server_socket = create_server_socket(port);

    // Listen for incoming connections
    listen(server_socket, SOMAXCONN);

    // Accept connections and process requests
    while (1) {
        // Accept a new connection
        int client_socket = accept(server_socket, NULL, NULL);

        // Process the request
        process_request(client_socket, root, index, not_found);

        // Close the client socket
        close(client_socket);
    }

    // Close the server socket
    close(server_socket);

    return EXIT_SUCCESS;
}

int create_server_socket(int port) {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(port);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    return server_socket;
}

void process_request(int client_socket, char *root, char *index, char *not_found) {
    // Read the request from the client
    char request[DEFAULT_BUFFER_SIZE];
    int n = read(client_socket, request, sizeof(request));
    if (n == -1) {
        perror("read");
        return;
    }

    // Parse the request
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *protocol = strtok(NULL, "\r\n");

    // Check if the request is valid
    if (strcmp(method, "GET") != 0 || strcmp(protocol, "HTTP/1.1") != 0) {
        // Send a 400 Bad Request response
        char response[DEFAULT_BUFFER_SIZE];
        sprintf(response, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n");
        write(client_socket, response, strlen(response));
        return;
    }

    // Find the file to serve
    char file[strlen(root) + strlen(path) + 1];
    sprintf(file, "%s%s", root, path);

    // Check if the file exists
    if (access(file, F_OK) != 0) {
        // Send a 404 Not Found response
        char response[DEFAULT_BUFFER_SIZE];
        sprintf(response, "HTTP/1.1 404 Not Found\r\nContent-Length: %d\r\nContent-Type: text/html\r\n\r\n%s", strlen(not_found), not_found);
        write(client_socket, response, strlen(response));
        return;
    }

    // Send the file to the client
    FILE *fp = fopen(file, "r");
    char buffer[DEFAULT_BUFFER_SIZE];
    while ((n = fread(buffer, 1, sizeof(buffer), fp)) > 0) {
        write(client_socket, buffer, n);
    }
    fclose(fp);
}