//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void* handle_client(void* client_sock);
void send_joke(int sock);
char* get_random_joke();

const char* jokes[] = {
    "Why don't scientists trust atoms? Because they make up everything!",
    "Why did the scarecrow win an award? Because he was outstanding in his field!",
    "I told my wife she was drawing her eyebrows too high. She looked surprised!",
    "Why don’t skeletons fight each other? They don’t have the guts.",
    "What do you call fake spaghetti? An impasta!"
};

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Define the address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("🎉 Server is listening on port %d...\n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("🎉 New connection established!\n");

        pthread_t tid;
        if (pthread_create(&tid, NULL, handle_client, (void*)&new_socket) != 0) {
            perror("Failed to create thread");
        }
        
        // It's good practice to detach the thread when you're done.
        pthread_detach(tid);
    }

    return 0;
}

void* handle_client(void* client_sock) {
    int sock = *(int*)client_sock;
    char buffer[BUFFER_SIZE] = {0};

    // Send jokes to the client
    while (1) {
        send_joke(sock);
        sleep(5); // Send a joke every 5 seconds

        // Receive message from client
        int bytes_read = read(sock, buffer, BUFFER_SIZE);
        if (bytes_read > 0) {
            buffer[bytes_read] = '\0'; // Null terminate the string
            printf("📩 Client says: %s\n", buffer);
        } else {
            printf("❌ Client disconnected!\n");
            break;
        }
    }
    close(sock);
    return NULL;
}

void send_joke(int sock) {
    char* joke = get_random_joke();
    send(sock, joke, strlen(joke), 0);
    printf("🤡 Sent a joke to the client: %s\n", joke);
}

char* get_random_joke() {
    int random_index = rand() % (sizeof(jokes) / sizeof(jokes[0]));
    return jokes[random_index];
}