//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MYSTIC_PORT 8080
#define BUFFER_SIZE 1024

void conjure_magic(int client_socket);
void unveil_message(int client_socket, const char *header, const char *message);

int main() {
    int spellbook = socket(AF_INET, SOCK_STREAM, 0);
    if (spellbook < 0) {
        perror("Unable to cast the socket spell");
        return 1;
    }

    struct sockaddr_in incantation;
    incantation.sin_family = AF_INET;
    incantation.sin_addr.s_addr = INADDR_ANY;
    incantation.sin_port = htons(MYSTIC_PORT);

    if (bind(spellbook, (struct sockaddr *)&incantation, sizeof(incantation)) < 0) {
        perror("Failed to bind the magic incantation");
        close(spellbook);
        return 1;
    }

    if (listen(spellbook, 5) < 0) {
        perror("Cannot listen to the whispers of the net");
        close(spellbook);
        return 1;
    }

    printf("The server has awoken on port %d...\n", MYSTIC_PORT);

    while (1) {
        int enchanter_socket = accept(spellbook, NULL, NULL);
        if (enchanter_socket < 0) {
            perror("Failed to accept the calling of the spirits");
            continue;
        }
        conjure_magic(enchanter_socket);
        close(enchanter_socket);
    }

    close(spellbook);
    return 0;
}

void conjure_magic(int client_socket) {
    char buffer[BUFFER_SIZE] = {0};
    read(client_socket, buffer, BUFFER_SIZE);
    
    printf("An invocation has been received:\n%s\n", buffer);

    const char *header = "HTTP/1.1 200 OK\r\n"
                         "Content-Type: text/html\r\n"
                         "Connection: close\r\n\r\n";
    const char *message = "<html><body><h1>Welcome to the Enchanted Realm!</h1>"
                          "<p>Your wishes shall be granted!</p></body></html>";
    
    unveil_message(client_socket, header, message);
}

void unveil_message(int client_socket, const char *header, const char *message) {
    send(client_socket, header, strlen(header), 0);
    send(client_socket, message, strlen(message), 0);
    printf("The magical response has been sent forth!\n");
}