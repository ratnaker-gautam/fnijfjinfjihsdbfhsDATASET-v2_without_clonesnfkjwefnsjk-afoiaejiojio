//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define MAX_DATA_SIZE 1024

struct client_info {
    int sockfd;
    char username[50];
    char password[50];
};

struct client_info clients[MAX_CLIENTS];
int num_clients = 0;

pthread_mutex_t client_lock;

void *handle_client(void *arg) {
    struct client_info *client = (struct client_info *)arg;
    int sockfd = client->sockfd;
    char username[50];
    char password[50];

    // Receive username and password
    recv(sockfd, username, sizeof(username), 0);
    recv(sockfd, password, sizeof(password), 0);

    // Check if username and password are valid
    if (strcmp(username, "admin") != 0 || strcmp(password, "password") != 0) {
        send(sockfd, "Invalid credentials", strlen("Invalid credentials"), 0);
        close(sockfd);
        pthread_exit(NULL);
    }

    // Send welcome message
    send(sockfd, "Welcome to the FTP server", strlen("Welcome to the FTP server"), 0);

    // Receive commands from client
    while (1) {
        char command[MAX_DATA_SIZE];
        recv(sockfd, command, sizeof(command), 0);

        // Parse command
        char *args[10];
        int num_args = 0;
        char *token = strtok(command, " ");
        while (token != NULL) {
            args[num_args] = token;
            num_args++;
            token = strtok(NULL, " ");
        }

        // Execute command
        if (strcmp(args[0], "ls") == 0) {
            // List files in current directory
            char files[MAX_DATA_SIZE];
            system("ls -l > files.txt");
            FILE *fp = fopen("files.txt", "r");
            fread(files, sizeof(files), 1, fp);
            fclose(fp);
            send(sockfd, files, strlen(files), 0);
        } else if (strcmp(args[0], "cd") == 0) {
            // Change current directory
            if (chdir(args[1]) == -1) {
                send(sockfd, "Error changing directory", strlen("Error changing directory"), 0);
            } else {
                send(sockfd, "Directory changed", strlen("Directory changed"), 0);
            }
        } else if (strcmp(args[0], "get") == 0) {
            // Download file
            char file_name[MAX_DATA_SIZE];
            strcpy(file_name, args[1]);
            FILE *fp = fopen(file_name, "rb");
            if (fp == NULL) {
                send(sockfd, "Error opening file", strlen("Error opening file"), 0);
            } else {
                char file_data[MAX_DATA_SIZE];
                while (fread(file_data, sizeof(file_data), 1, fp) > 0) {
                    send(sockfd, file_data, strlen(file_data), 0);
                }
                fclose(fp);
            }
        } else if (strcmp(args[0], "put") == 0) {
            // Upload file
            char file_name[MAX_DATA_SIZE];
            strcpy(file_name, args[1]);
            FILE *fp = fopen(file_name, "wb");
            if (fp == NULL) {
                send(sockfd, "Error creating file", strlen("Error creating file"), 0);
            } else {
                char file_data[MAX_DATA_SIZE];
                while (recv(sockfd, file_data, sizeof(file_data), 0) > 0) {
                    fwrite(file_data, sizeof(file_data), 1, fp);
                }
                fclose(fp);
            }
        } else if (strcmp(args[0], "quit") == 0) {
            // Quit FTP session
            send(sockfd, "Goodbye", strlen("Goodbye"), 0);
            close(sockfd);
            pthread_exit(NULL);
        }
    }

    return NULL;
}

int main() {
    int server_sockfd, client_sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;

    // Create server socket
    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Bind server socket to address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(21);
    if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_sockfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    // Initialize client lock
    pthread_mutex_init(&client_lock, NULL);

    // Main loop
    while (1) {
        // Accept incoming connection
        client_addr_len = sizeof(client_addr);
        client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sockfd == -1) {
            perror("accept");
            continue;
        }

        // Lock client lock
        pthread_mutex_lock(&client_lock);

        // Add client to list of clients
        clients[num_clients].sockfd = client_sockfd;
        strcpy(clients[num_clients].username, "");
        strcpy(clients[num_clients].password, "");
        num_clients++;

        // Unlock client lock
        pthread_mutex_unlock(&client_lock);

        // Create thread to handle client
        pthread_t thread;
        pthread_create(&thread, NULL, handle_client, (void *)&clients[num_clients - 1]);
    }

    // Close server socket
    close(server_sockfd);

    return 0;
}