//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>
#include <pthread.h>

// Define the maximum number of clients
#define MAX_CLIENTS 10

// Define the maximum size of a request
#define MAX_REQUEST_SIZE 1024

// Define the maximum size of a response
#define MAX_RESPONSE_SIZE 1024

// Define the port number
#define PORT 8080

// Define the file descriptor for the server socket
int server_fd;

// Define the array of client sockets
int client_fds[MAX_CLIENTS];

// Define the mutex for the array of client sockets
pthread_mutex_t client_fds_mutex;

// Define the condition variable for the array of client sockets
pthread_cond_t client_fds_cond;

// Define the function to handle client requests
void *handle_client(void *arg)
{
    // Get the client socket
    int client_fd = *(int *)arg;

    // Read the request from the client
    char request[MAX_REQUEST_SIZE];
    int request_len = read(client_fd, request, MAX_REQUEST_SIZE);

    // Parse the request
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Check if the request is valid
    if (strcmp(method, "GET") != 0 || strcmp(version, "HTTP/1.1") != 0)
    {
        // Send an error response
        char response[MAX_RESPONSE_SIZE];
        sprintf(response, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n");
        write(client_fd, response, strlen(response));

        // Close the client socket
        close(client_fd);

        return NULL;
    }

    // Get the file from the path
    char file[MAX_REQUEST_SIZE];
    strcpy(file, path);

    // Open the file
    FILE *fp = fopen(file, "r");

    // Check if the file was opened successfully
    if (fp == NULL)
    {
        // Send a 404 Not Found response
        char response[MAX_RESPONSE_SIZE];
        sprintf(response, "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n");
        write(client_fd, response, strlen(response));

        // Close the client socket
        close(client_fd);

        return NULL;
    }

    // Get the file size
    fseek(fp, 0, SEEK_END);
    int file_size = ftell(fp);
    rewind(fp);

    // Send the response
    char response[MAX_RESPONSE_SIZE];
    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Length: %d\r\n\r\n", file_size);
    write(client_fd, response, strlen(response));

    // Send the file
    char buffer[1024];
    while (fread(buffer, 1, sizeof(buffer), fp) > 0)
    {
        write(client_fd, buffer, sizeof(buffer));
    }

    // Close the file
    fclose(fp);

    // Close the client socket
    close(client_fd);

    return NULL;
}

// Define the function to accept client connections
void accept_clients()
{
    // Loop forever
    while (1)
    {
        // Accept a client connection
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);

        // Check if the client connection was accepted successfully
        if (client_fd == -1)
        {
            continue;
        }

        // Lock the array of client sockets
        pthread_mutex_lock(&client_fds_mutex);

        // Add the client socket to the array
        for (int i = 0; i < MAX_CLIENTS; i++)
        {
            if (client_fds[i] == -1)
            {
                client_fds[i] = client_fd;
                break;
            }
        }

        // Unlock the array of client sockets
        pthread_mutex_unlock(&client_fds_mutex);

        // Signal the condition variable for the array of client sockets
        pthread_cond_signal(&client_fds_cond);
    }
}

// Define the function to handle client requests
void handle_requests()
{
    // Loop forever
    while (1)
    {
        // Lock the array of client sockets
        pthread_mutex_lock(&client_fds_mutex);

        // Wait for a client socket to be available
        while (client_fds[0] == -1)
        {
            pthread_cond_wait(&client_fds_cond, &client_fds_mutex);
        }

        // Get the client socket
        int client_fd = client_fds[0];

        // Remove the client socket from the array
        for (int i = 0; i < MAX_CLIENTS; i++)
        {
            if (client_fds[i] == client_fd)
            {
                client_fds[i] = -1;
                break;
            }
        }

        // Unlock the array of client sockets
        pthread_mutex_unlock(&client_fds_mutex);

        // Handle the client request
        handle_client(&client_fd);
    }
}

int main()
{
    // Create the server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Check if the server socket was created successfully
    if (server_fd == -1)
    {
        perror("socket");
        exit(1);
    }

    // Set the server socket to be reusable
    int on = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on)) == -1)
    {
        perror("setsockopt");
        exit(1);
    }

    // Bind the server socket to the port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("bind");
        exit(1);
    }

    // Listen for client connections
    if (listen(server_fd, MAX_CLIENTS) == -1)
    {
        perror("listen");
        exit(1);
    }

    // Initialize the array of client sockets
    for (int i = 0; i < MAX_CLIENTS; i++)
    {
        client_fds[i] = -1;
    }

    // Initialize the mutex for the array of client sockets
    pthread_mutex_init(&client_fds_mutex, NULL);

    // Initialize the condition variable for the array of client sockets
    pthread_cond_init(&client_fds_cond, NULL);

    // Create a thread to accept client connections
    pthread_t accept_clients_thread;
    if (pthread_create(&accept_clients_thread, NULL, (void *(*)(void *))accept_clients, NULL) != 0)
    {
        perror("pthread_create");
        exit(1);
    }

    // Create a thread to handle client requests
    pthread_t handle_requests_thread;
    if (pthread_create(&handle_requests_thread, NULL, (void *(*)(void *))handle_requests, NULL) != 0)
    {
        perror("pthread_create");
        exit(1);
    }

    // Join the threads
    pthread_join(accept_clients_thread, NULL);
    pthread_join(handle_requests_thread, NULL);

    return 0;
}