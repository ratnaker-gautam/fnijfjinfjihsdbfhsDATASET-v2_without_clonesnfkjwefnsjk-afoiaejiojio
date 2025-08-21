//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 256

const char *potions[][2] = {
    {"Healing Potion", "1. Brew with Unicorn Hair\n2. Add Phoenix Feather\n3. Stir counter-clockwise"},
    {"Invisibility Potion", "1. Mix with Essence of Nightshade\n2. Whisper 'Hocus Pocus'\n3. Wait one minute"},
    {"Strength Potion", "1. Combine Ogre Tooth and Dragon Scale\n2. Heat to 200 degrees\n3. Await transformation"},
    {"Wisdom Potion", "1. Soak Fluttering Owl Wings\n2. Infuse with Moonlight\n3. Drink under a crescent moon"},
};

void serve_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    read(client_socket, buffer, BUFFER_SIZE);
    printf("Request for: %s\n", buffer);
    
    // Look for the potion in the list
    for (int i = 0; i < sizeof(potions) / sizeof(potions[0]); i++) {
        if (strcasecmp(buffer, potions[i][0]) == 0) {
            send(client_socket, potions[i][1], strlen(potions[i][1]), 0);
            break;
        }
    }
    
    // If potion not found
    send(client_socket, "Potion not found!", 18, 0);
    close(client_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Setting options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Potion Server is running. Listening on port %d...\n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }
        serve_client(new_socket);
    }

    return 0;
}