//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: distributed
// Distributed Database Indexing System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 1024
#define INDEX_FILE "index.txt"
#define DATA_FILE "data.txt"

struct IndexEntry {
    char *key;
    char *value;
};

void handle_client(int sock) {
    char buffer[BUFFER_SIZE];
    char *key, *value;
    int ret;

    // Read the key from the client
    ret = read(sock, buffer, BUFFER_SIZE);
    if (ret <= 0) {
        printf("Error reading from client\n");
        return;
    }
    key = strdup(buffer);

    // Look up the value in the index
    FILE *index = fopen(INDEX_FILE, "r");
    if (index == NULL) {
        printf("Error opening index file\n");
        return;
    }
    while (fgets(buffer, BUFFER_SIZE, index) != NULL) {
        char *line = strdup(buffer);
        char *ptr = strtok(line, " ");
        if (strcmp(ptr, key) == 0) {
            // Found the key, read the value
            ptr = strtok(NULL, " ");
            value = strdup(ptr);
            break;
        }
        free(line);
    }
    fclose(index);

    // Send the value back to the client
    if (value != NULL) {
        printf("Sending value %s\n", value);
        send(sock, value, strlen(value), 0);
    } else {
        printf("Key not found\n");
        send(sock, "Key not found", strlen("Key not found"), 0);
    }
}

int main(int argc, char *argv[]) {
    int sock, new_sock;
    socklen_t client_len;
    struct sockaddr_in server_addr, client_addr;

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Error creating socket\n");
        return 1;
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        printf("Error listening on socket\n");
        return 1;
    }

    // Accept incoming connections
    while (1) {
        client_len = sizeof(client_addr);
        new_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (new_sock < 0) {
            printf("Error accepting connection\n");
            return 1;
        }

        // Handle the client connection
        handle_client(new_sock);

        // Close the client socket
        close(new_sock);
    }

    // Close the server socket
    close(sock);

    return 0;
}