//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: distributed
// server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define DICTIONARY_SIZE 10000

char dictionary[DICTIONARY_SIZE][50];
int dict_count = 0;

void load_dictionary() {
    FILE *file = fopen("dictionary.txt", "r");
    if (!file) {
        perror("Failed to open dictionary file");
        exit(1);
    }
    while (fgets(dictionary[dict_count], sizeof(dictionary[0]), file)) {
        dictionary[dict_count][strcspn(dictionary[dict_count], "\n")] = 0; // Remove newline
        dict_count++;
    }
    fclose(file);
}

int check_word(char *word) {
    for (int i = 0; i < dict_count; i++) {
        if (strcmp(dictionary[i], word) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

void *handle_client(void *client_socket) {
    int sock = *(int *)client_socket;
    free(client_socket);
    char buffer[BUFFER_SIZE];
    
    while (recv(sock, buffer, sizeof(buffer), 0) > 0) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline
        if (check_word(buffer)) {
            send(sock, "Correct\n", 8, 0);
        } else {
            send(sock, "Incorrect\n", 10, 0);
        }
    }
    close(sock);
    return NULL;
}

int main() {
    load_dictionary();
    
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1, addr_len = sizeof(address);
    
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }
    
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Server listening on port %d\n", PORT);
    
    while ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addr_len))) {
        printf("Accepted new connection\n");
        pthread_t tid;
        int *new_sock = malloc(sizeof(int));
        *new_sock = new_socket;
        pthread_create(&tid, NULL, handle_client, new_sock);
        pthread_detach(tid);
    }
    
    return 0;
}