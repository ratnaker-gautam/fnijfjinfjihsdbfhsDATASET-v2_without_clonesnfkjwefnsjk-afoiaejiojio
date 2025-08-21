//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: energetic
// server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define MAX_CONNECTIONS 5
#define MAX_QUOTES 5

const char *quotes[MAX_QUOTES] = {
    "Believe you can and you're halfway there.",
    "Act as if what you do makes a difference. It does.",
    "Success is not the key to happiness. Happiness is the key to success.",
    "The only way to do great work is to love what you do.",
    "You are never too old to set another goal or to dream a new dream."
};

void serve_client(int new_socket) {
    srand(time(0));
    int quote_index = rand() % MAX_QUOTES;
    send(new_socket, quotes[quote_index], strlen(quotes[quote_index]), 0);
    printf("Sent quote to client: %s\n", quotes[quote_index]);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket Failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("Set Sock Opt Failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind Failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("Listen Failed");
        exit(EXIT_FAILURE);
    }

    printf("🏆 Server is up and ready to inspire! Listening on port %d\n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept Failed");
            exit(EXIT_FAILURE);
        }

        printf("🌟 New client connected!\n");
        serve_client(new_socket);
        close(new_socket);
    }

    return 0;
}