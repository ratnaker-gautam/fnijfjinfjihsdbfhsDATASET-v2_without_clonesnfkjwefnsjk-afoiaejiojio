//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: multivariable
#define _XOPEN_SOURCE 700
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

#define PORT_MIN 1024
#define PORT_MAX 65535
#define MAX_CONNECTIONS 1000
#define MAX_LOG_ENTRIES 10000

typedef struct {
    char *ip;
    char *port;
    time_t timestamp;
    int count;
} log_entry;

pthread_mutex_t log_lock;
log_entry log[MAX_LOG_ENTRIES];
int log_index = 0;

void *handle_connection(void *arg) {
    int fd = *(int *)arg;
    char buf[1024];
    int bytes_read;

    while ((bytes_read = read(fd, buf, sizeof(buf))) > 0) {
        // Parse the request
        char *method = strtok(buf, " ");
        char *path = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Check if the request is valid
        if (strcmp(method, "GET") != 0 || strcmp(path, "/") != 0 || strcmp(version, "HTTP/1.1") != 0) {
            // Send a 400 Bad Request response
            write(fd, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n", strlen("HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n"));
            close(fd);
            return NULL;
        }

        // Log the request
        pthread_mutex_lock(&log_lock);
        log[log_index].ip = strdup(arg);
        log[log_index].port = getpeername(fd, NULL, NULL);
        log[log_index].timestamp = time(NULL);
        log[log_index].count = 1;
        log_index++;
        pthread_mutex_unlock(&log_lock);

        // Send a 200 OK response
        write(fd, "HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n", strlen("HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n"));
        close(fd);
        return NULL;
    }

    if (bytes_read == 0) {
        // The client closed the connection
        close(fd);
        return NULL;
    } else {
        // An error occurred
        perror("read");
        close(fd);
        return NULL;
    }
}

int main(int argc, char **argv) {
    int listen_fd, conn_fd;
    struct sockaddr_in addr;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Parse the port number
    int port = atoi(argv[1]);
    if (port < PORT_MIN || port > PORT_MAX) {
        fprintf(stderr, "Invalid port number: %d\n", port);
        return EXIT_FAILURE;
    }

    // Create a listening socket
    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the socket options
    int on = 1;
    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on)) == -1) {
        perror("setsockopt");
        return EXIT_FAILURE;
    }

    // Bind the socket to the port
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(listen_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for connections
    if (listen(listen_fd, MAX_CONNECTIONS) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Initialize the thread pool
    pthread_t threads[MAX_CONNECTIONS];
    int thread_index = 0;

    // Accept connections and handle them in threads
    while (1) {
        if ((conn_fd = accept(listen_fd, NULL, NULL)) == -1) {
            perror("accept");
            continue;
        }

        pthread_create(&threads[thread_index], NULL, handle_connection, &conn_fd);
        thread_index++;
        if (thread_index == MAX_CONNECTIONS) {
            thread_index = 0;
        }
    }

    // Close the listening socket
    close(listen_fd);

    return EXIT_SUCCESS;
}