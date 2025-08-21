//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: scientific
// Scientific Web Server v1.0

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct element {
    char *name;
    char *value;
};

struct experiment {
    int id;
    char *title;
    struct element *params;
};

struct experiment experiments[] = {
    {1, "Title 1", {{"param1", "value1"}, {"param2", "value2"}}},
    {2, "Title 2", {{"param3", "value3"}, {"param4", "value4"}}},
    {3, "Title 3", {{"param5", "value5"}, {"param6", "value6"}}},
};

int main(int argc, char *argv[]) {
    int server_fd, client_fd;
    socklen_t client_len = sizeof(struct sockaddr_in);
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];
    int i, j;

    // Create server socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set address and port number
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind server socket to address and port
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connection
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            perror("Accept failed");
            exit(1);
        }

        // Read request from client
        read(client_fd, buffer, 1024);

        // Parse request and send response
        for (i = 0; i < sizeof(experiments)/sizeof(struct experiment); i++) {
            if (strstr(buffer, experiments[i].title) != NULL) {
                // Send response
                send(client_fd, experiments[i].params, strlen(experiments[i].params), 0);
                break;
            }
        }

        // Close connection
        close(client_fd);
    }

    return 0;
}