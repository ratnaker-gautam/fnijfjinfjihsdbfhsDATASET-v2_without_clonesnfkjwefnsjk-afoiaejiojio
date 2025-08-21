//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <errno.h>

#define BUFSIZE 4096

struct request_t {
    char *method;           // "GET" or "POST"
    char *path;             // "/index.html"
    char *version;          // "HTTP/1.1"
    char *headers;         // Additional headers sent by the client
    char *body;             // POST data (if any)
};

struct response_t {
    char *status;          // "200 OK" or "404 Not Found"
    char *headers;         // Additional headers sent to the client
    char *body;             // The response body
};

int create_server_socket(int port)
{
    int sockfd;
    struct sockaddr_in addr;

    // Create a socket.
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    // Set the socket options.
    int yes = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) < 0) {
        perror("setsockopt");
        return -1;
    }

    // Bind the socket to the port.
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *) &addr, sizeof(addr)) < 0) {
        perror("bind");
        return -1;
    }

    // Listen for incoming connections.
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        return -1;
    }

    return sockfd;
}

int accept_client_connection(int server_sockfd)
{
    int client_sockfd;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len;

    // Accept the incoming connection.
    client_sockfd = accept(server_sockfd, (struct sockaddr *) &client_addr, &client_addr_len);
    if (client_sockfd < 0) {
        perror("accept");
        return -1;
    }

    return client_sockfd;
}

struct request_t *parse_request(char *request_string)
{
    struct request_t *request;
    char *line, *c;

    // Allocate memory for the request object.
    request = malloc(sizeof(struct request_t));
    if (request == NULL) {
        fprintf(stderr, "Out of memory!\n");
        return NULL;
    }

    // Parse the request line.
    line = strtok(request_string, "\r\n");
    char *method = strtok(line, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, " ");

    // Store the request line information.
    request->method = strdup(method);
    request->path = strdup(path);
    request->version = strdup(version);

    // Parse the request headers.
    request->headers = strdup("");
    while ((line = strtok(NULL, "\r\n")) != NULL) {
        if (strcmp(line, "") == 0) {
            break;
        }
        request->headers = realloc(request->headers, strlen(request->headers) + strlen(line) + 2);
        strcat(request->headers, line);
        strcat(request->headers, "\r\n");
    }

    // Parse the request body.
    if (strcmp(request->method, "POST") == 0) {
        // Get the content length.
        c = strstr(request->headers, "Content-Length: ");
        if (c == NULL) {
            request->body = strdup("");
        } else {
            c += strlen("Content-Length: ");
            int content_length = atoi(c);
            request->body = malloc(content_length + 1);
            fread(request->body, content_length, 1, stdin);
            request->body[content_length] = '\0';
        }
    } else {
        request->body = strdup("");
    }

    return request;
}

struct response_t *create_response(struct request_t *request)
{
    struct response_t *response;

    // Allocate memory for the response object.
    response = malloc(sizeof(struct response_t));
    if (response == NULL) {
        fprintf(stderr, "Out of memory!\n");
        return NULL;
    }

    // Set the response status.
    response->status = strdup("200 OK");

    // Set the response headers.
    response->headers = strdup("");
    strcat(response->headers, "Content-Type: text/html\r\n");
    strcat(response->headers, "\r\n");

    // Set the response body.
    char *body = "<h1>Hello, world!</h1>";
    response->body = strdup(body);

    return response;
}

void send_response(int client_sockfd, struct response_t *response)
{
    // Send the response status.
    write(client_sockfd, response->status, strlen(response->status));

    // Send the response headers.
    write(client_sockfd, response->headers, strlen(response->headers));

    // Send the response body.
    write(client_sockfd, response->body, strlen(response->body));
}

void close_client_connection(int client_sockfd)
{
    close(client_sockfd);
}

int main(int argc, char *argv[])
{
    // Create the server socket.
    int server_sockfd = create_server_socket(8080);
    if (server_sockfd < 0) {
        return -1;
    }

    // Main loop.
    while (1) {
        // Accept the incoming connection.
        int client_sockfd = accept_client_connection(server_sockfd);
        if (client_sockfd < 0) {
            continue;
        }

        // Read the request.
        char request_string[BUFSIZE];
        int bytes_read = read(client_sockfd, request_string, BUFSIZE - 1);
        request_string[bytes_read] = '\0';

        // Parse the request.
        struct request_t *request = parse_request(request_string);

        // Create the response.
        struct response_t *response = create_response(request);

        // Send the response.
        send_response(client_sockfd, response);

        // Close the client connection.
        close_client_connection(client_sockfd);

        // Free the request and response objects.
        free(request->method);
        free(request->path);
        free(request->version);
        free(request->headers);
        free(request->body);
        free(response->status);
        free(response->headers);
        free(response->body);
        free(request);
        free(response);
    }

    // Close the server socket.
    close(server_sockfd);

    return 0;
}