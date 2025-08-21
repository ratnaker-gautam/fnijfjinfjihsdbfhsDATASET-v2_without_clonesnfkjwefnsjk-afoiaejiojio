//GEMINI-pro DATASET v1.0 Category: Networking ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <time.h>

#define MAX_LINE 1024
#define HTTP_OK "HTTP/1.1 200 OK\r\n"
#define HTTP_NOT_FOUND "HTTP/1.1 404 Not Found\r\n"

typedef struct {
    char *path;
    char *content_type;
    void *content;
    size_t content_length;
} resource;

resource resources[] = {
    { "/", "text/html", "<h1>Hello, world!</h1>", 22 },
    { "/favicon.ico", "image/x-icon", NULL, 0 },
};

int main(int argc, char *argv[]) {
    int listenfd, connfd;
    struct sockaddr_in servaddr;

    // Create a listening socket
    if ((listenfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(8080);

    // Bind the socket to the server address
    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listenfd, 10) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        // Accept an incoming connection
        if ((connfd = accept(listenfd, NULL, NULL)) < 0) {
            perror("accept");
            continue;
        }

        // Read the request line
        char request_line[MAX_LINE];
        if (read(connfd, request_line, MAX_LINE) < 0) {
            perror("read");
            close(connfd);
            continue;
        }

        // Parse the request line
        char *method = strtok(request_line, " ");
        char *path = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Find the resource
        resource *resource = NULL;
        for (int i = 0; i < sizeof(resources) / sizeof(resource); i++) {
            if (strcmp(path, resources[i].path) == 0) {
                resource = &resources[i];
                break;
            }
        }

        // Send the response
        if (resource == NULL) {
            // 404 Not Found
            write(connfd, HTTP_NOT_FOUND, strlen(HTTP_NOT_FOUND));
        } else {
            // 200 OK
            write(connfd, HTTP_OK, strlen(HTTP_OK));
            write(connfd, "Content-Type: ", 14);
            write(connfd, resource->content_type, strlen(resource->content_type));
            write(connfd, "\r\n", 2);
            write(connfd, "Content-Length: ", 16);
            char content_length[12];
            sprintf(content_length, "%zu", resource->content_length);
            write(connfd, content_length, strlen(content_length));
            write(connfd, "\r\n\r\n", 4);
            write(connfd, resource->content, resource->content_length);
        }

        // Close the connection
        close(connfd);
    }

    // Close the listening socket
    close(listenfd);
    return 0;
}