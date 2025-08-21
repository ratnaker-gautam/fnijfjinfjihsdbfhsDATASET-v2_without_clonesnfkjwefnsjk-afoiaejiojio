//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_USERS 5
#define MAX_BOOK_SIZE 1024
#define MAX_MESSAGE_LENGTH 256

char ebook[MAX_BOOK_SIZE];
char users[MAX_USERS][50];
int user_count = 0;
pthread_mutex_t lock;

void *read_ebook(void *socket_desc) {
    int sock = *(int *) socket_desc;
    char buffer[MAX_MESSAGE_LENGTH];

    while (1) {
        pthread_mutex_lock(&lock);
        write(sock, ebook, strlen(ebook));
        pthread_mutex_unlock(&lock);
        sleep(5);
    }
    
    return NULL;
}

void *chat(void *socket_desc) {
    int sock = *(int *) socket_desc;
    char message[MAX_MESSAGE_LENGTH];

    while (1) {
        bzero(message, MAX_MESSAGE_LENGTH);
        read(sock, message, sizeof(message));
        if (strcmp(message, "exit") == 0) {
            break;
        }

        pthread_mutex_lock(&lock);
        printf("User %d: %s\n", sock, message);
        pthread_mutex_unlock(&lock);
    }
    
    return NULL;
}

void *user_session(void *socket_desc) {
    int sock = *(int *) socket_desc;
    pthread_t read_thread, chat_thread;

    // Create a thread for reading the ebook
    pthread_create(&read_thread, NULL, read_ebook, socket_desc);
    
    // Create a thread for chat
    pthread_create(&chat_thread, NULL, chat, socket_desc);

    // Wait for threads to finish
    pthread_join(read_thread, NULL);
    pthread_join(chat_thread, NULL);
    
    close(sock);
    return NULL;
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    pthread_mutex_init(&lock, NULL);

    // Open the ebook file
    FILE *file = fopen("ebook.txt", "r");
    if (!file) {
        perror("Could not open ebook file");
        exit(EXIT_FAILURE);
    }
    fread(ebook, sizeof(char), MAX_BOOK_SIZE, file);
    fclose(file);

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }
    
    // Forcefully attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }
    
    // Listen for connections
    if (listen(server_fd, MAX_USERS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server started... Waiting for users to connect...\n");

    while (user_count < MAX_USERS) {
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        if (new_socket < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        pthread_mutex_lock(&lock);
        sprintf(users[user_count++], "User %d", new_socket);
        pthread_mutex_unlock(&lock);

        printf("User %d connected\n", new_socket);

        pthread_t session_thread;
        pthread_create(&session_thread, NULL, user_session, (void *)&new_socket);
    }

    // Close the server socket
    close(server_fd);
    pthread_mutex_destroy(&lock);
    
    return 0;
}