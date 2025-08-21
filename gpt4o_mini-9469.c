//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

// The fire-breathing dragon who oversees our chat kingdom
void *client_handler(void *socket_desc);

// The magic spell that greets newcomers to the chat kingdom
void welcome_message(int client_socket) {
    char *welcome = "🦄 Welcome to the Enchanted Chat Kingdom! 🦄\n";
    send(client_socket, welcome, strlen(welcome), 0);
}

// Structure to store client information
typedef struct {
    int sock;
    struct sockaddr_in addr;
} client_t;

// The array of clients in our magical realm
client_t *clients[MAX_CLIENTS];
pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to broadcast messages to all connected clients
void send_message_to_all_clients(const char *message, int sender_socket) {
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i] != NULL && clients[i]->sock != sender_socket) {
            send(clients[i]->sock, message, strlen(message), 0);
        }
    }
    pthread_mutex_unlock(&clients_mutex);
}

// The dragon's den, where the chat server resides
int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    pthread_t thread_id;

    // Create a socket using the ancient spells of the net
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("🔥 Dragon failed to create socket!");
        return EXIT_FAILURE;
    }

    // Prepare to bind our socket to the royal lands
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("⚔️ Binding spell failed!");
        return EXIT_FAILURE;
    }

    // Let the chat festivities begin!
    listen(server_socket, MAX_CLIENTS);
    printf("🧙‍♂️ Chat kingdom is open on port %d! 🧙‍♂️\n", PORT);

    while (1) {
        // Await new warriors (clients)
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("🦖 A monster attacked the connection!");
            continue;
        }

        // The voice of a new visitor echoing through the realm
        printf("🌟 A new adventurer has arrived! 🌟\n");

        // Greet the new warrior with a fair welcome
        welcome_message(client_socket);

        // Create a new warrior (client)
        client_t *new_client = malloc(sizeof(client_t));
        new_client->sock = client_socket;
        new_client->addr = client_addr;

        // Add new warrior to our magical tome of clients
        pthread_mutex_lock(&clients_mutex);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i] == NULL) {
                clients[i] = new_client;
                break;
            }
        }
        pthread_mutex_unlock(&clients_mutex);

        // Allow the warrior to embark on their chatting quest
        if (pthread_create(&thread_id, NULL, client_handler, (void *)new_client) < 0) {
            perror("💔 Failed to create thread for new warrior!");
            return EXIT_FAILURE;
        }
    }

    return 0;
}

// The adventures of each client in our magical chat
void *client_handler(void *socket_desc) {
    char message[BUFFER_SIZE];
    int read_size;
    client_t *client = (client_t *)socket_desc;

    while ((read_size = recv(client->sock, message, sizeof(message), 0)) > 0) {
        message[read_size] = '\0'; // Null-terminate the message
        printf("🔮 Adventurer sent a message: %s\n", message);
        send_message_to_all_clients(message, client->sock);
    }

    // The quest has ended for this warrior
    printf("🧝 Adventurer departed the kingdom! 🧝\n");
    
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i] == client) {
            clients[i] = NULL;
            break;
        }
    }
    pthread_mutex_unlock(&clients_mutex);

    close(client->sock);
    free(client);
    return NULL;
}