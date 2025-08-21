//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 8192

void *handle_client(void *arg);
void forward_request(int client_sock, char *request, char *hostname, int port);
int parse_request(char *request, char *hostname, int *port);
void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int server_sock, new_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        error("ERROR opening socket");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("ERROR on binding");
    }

    if (listen(server_sock, 5) < 0) {
        error("ERROR on listen");
    }

    printf("Proxy server running on port %d\n", PORT);

    while (1) {
        new_sock = accept(server_sock, (struct sockaddr *)&client_addr, &addr_len);
        if (new_sock < 0) {
            error("ERROR on accept");
        }
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void *)&new_sock) != 0) {
            error("ERROR creating thread");
        }
        pthread_detach(thread_id);
    }

    close(server_sock);
    return 0;
}

void *handle_client(void *arg) {
    int client_sock = *(int *)arg;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    memset(buffer, 0, BUFFER_SIZE);
    bytes_read = read(client_sock, buffer, BUFFER_SIZE - 1);
    if (bytes_read <= 0) {
        close(client_sock);
        return NULL;
    }

    char hostname[256];
    int port = 80; // Default HTTP Port
    if (!parse_request(buffer, hostname, &port)) {
        fprintf(stderr, "Failed to parse request\n");
        close(client_sock);
        return NULL;
    }

    forward_request(client_sock, buffer, hostname, port);
    close(client_sock);
    return NULL;
}

int parse_request(char *request, char *hostname, int *port) {
    char *method, *url, *version, *host_header;
    char *ptr = strtok(request, "\r\n");
    
    if (ptr == NULL) {
        return 0;
    }

    method = strtok(ptr, " ");
    url = strtok(NULL, " ");
    version = strtok(NULL, " ");

    if (url == NULL || method == NULL) {
        return 0;
    }

    if (strncmp(url, "http://", 7) == 0) {
        url += 7; // Skip 'http://'
    }
    
    host_header = strtok(url, "/");
    char *port_ptr = strchr(host_header, ':');

    if (port_ptr != NULL) {
        *port = atoi(port_ptr + 1);
        *port_ptr = '\0';
    }

    strcpy(hostname, host_header);
    return 1;
}

void forward_request(int client_sock, char *request, char *hostname, int port) {
    int remote_sock;
    struct sockaddr_in remote_addr;
    char buffer[BUFFER_SIZE];
    int bytes_read, bytes_sent;

    remote_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (remote_sock < 0) {
        error("ERROR opening socket to remote");
    }

    memset(&remote_addr, 0, sizeof(remote_addr));
    remote_addr.sin_family = AF_INET;
    remote_addr.sin_port = htons(port);
    remote_addr.sin_addr.s_addr = inet_addr(hostname);

    if (connect(remote_sock, (struct sockaddr *)&remote_addr, sizeof(remote_addr)) < 0) {
        error("ERROR connecting to remote server");
    }

    bytes_sent = write(remote_sock, request, strlen(request));
    if (bytes_sent < 0) {
        error("ERROR sending request to remote server");
    }

    while ((bytes_read = read(remote_sock, buffer, BUFFER_SIZE)) > 0) {
        write(client_sock, buffer, bytes_read);
    }

    close(remote_sock);
}