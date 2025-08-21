//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define PORT 8080

struct request {
    int sock;
    char *method;
    char *uri;
    char *query;
    char *headers;
};

void handle_request(int sock, struct request *req) {
    char *method = req->method;
    char *uri = req->uri;
    char *query = req->query;
    char *headers = req->headers;

    // Handle request
    if (strcmp(method, "GET") == 0) {
        handle_get_request(sock, uri, query, headers);
    } else if (strcmp(method, "POST") == 0) {
        handle_post_request(sock, uri, query, headers);
    } else {
        printf("Unsupported method: %s\n", method);
        close(sock);
        return;
    }
}

void handle_get_request(int sock, char *uri, char *query, char *headers) {
    // Handle GET request
    printf("GET request for %s?%s\n", uri, query);
    send_response(sock, 200, "OK", "text/plain");
    send_data(sock, "Hello, world!");
    close(sock);
}

void handle_post_request(int sock, char *uri, char *query, char *headers) {
    // Handle POST request
    printf("POST request for %s\n", uri);
    send_response(sock, 200, "OK", "text/plain");
    send_data(sock, "Hello, world!");
    close(sock);
}

void send_response(int sock, int status_code, char *status_message, char *content_type) {
    char response[] = "HTTP/1.1 ";
    strcat(response, status_message);
    strcat(response, " \n");
    send(sock, response, strlen(response), 0);
}

void send_data(int sock, char *data) {
    send(sock, data, strlen(data), 0);
}

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(1);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(1);
    }

    listen(sock, 3);

    pthread_t thread;
    struct request req;

    while (1) {
        // Accept connection
        sock = accept(sock, NULL, NULL);

        // Create a new thread to handle the request
        pthread_create(&thread, NULL, handle_request, &req);

        // Get the request
        recv_request(sock, &req);

        // Wait for the thread to finish
        pthread_join(thread, NULL);
    }

    close(sock);

    return 0;
}

void recv_request(int sock, struct request *req) {
    char buffer[1024];
    int len = recv(sock, buffer, 1024, 0);
    if (len < 0) {
        perror("recv() failed");
        close(sock);
        return;
    }

    req->sock = sock;
    req->method = buffer;
    req->uri = buffer + strlen(buffer) + 1;
    req->query = NULL;
    req->headers = NULL;

    // Parse request headers
    char *token = strtok(req->headers, "\r\n");
    while (token != NULL) {
        if (strncmp(token, "Content-Length:", 12) == 0) {
            req->query = malloc(atol(token + 12));
            int len = recv(sock, req->query, atol(token + 12), 0);
            if (len < 0) {
                perror("recv() failed");
                close(sock);
                return;
            }
        } else if (strncmp(token, "Content-Type:", 12) == 0) {
            // Parse content type
            char *type = token + 12;
            if (strcmp(type, "application/x-www-form-urlencoded") == 0) {
                // Parse query string
                char *query = malloc(1024);
                int len = recv(sock, query, 1024, 0);
                if (len < 0) {
                    perror("recv() failed");
                    close(sock);
                    return;
                }
                req->query = query;
            }
        }
        token = strtok(NULL, "\r\n");
    }
}