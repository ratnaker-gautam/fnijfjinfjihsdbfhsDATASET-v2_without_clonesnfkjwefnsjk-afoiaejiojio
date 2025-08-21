//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define DIARY_PORT 8080
#define DIARY_ADDRESS "127.0.0.1"

struct entry {
    char date[20];
    char description[100];
};

int main() {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];
    struct entry entry;

    // Create a server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(DIARY_ADDRESS);
    server.sin_port = htons(DIARY_PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", DIARY_PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Read the client's message
        read(client_sock, buffer, 256);
        buffer[256] = '\0';

        // Parse the message and add it to the diary
        sscanf(buffer, "%s %s", entry.date, entry.description);
        printf("Received entry: %s %s\n", entry.date, entry.description);

        // Write the entry to the diary file
        FILE *diary = fopen("diary.txt", "a");
        fprintf(diary, "%s %s\n", entry.date, entry.description);
        fclose(diary);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}