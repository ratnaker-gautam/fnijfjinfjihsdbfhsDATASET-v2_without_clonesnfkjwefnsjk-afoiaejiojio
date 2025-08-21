//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_DIARY_LENGTH 1024
#define MAX_ENTRIES 100

struct diary_entry {
    char date[20];
    char entry[1024];
};

int main() {
    int sock, conn_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[2048];
    struct diary_entry entries[MAX_ENTRIES];
    int i, j;

    // Create a server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(1234);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    conn_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (conn_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Read the client's diary entries
    while (1) {
        // Read a diary entry from the client
        read(conn_sock, buffer, 2048);
        buffer[2047] = '\0'; // null-terminate the string

        // Parse the diary entry and add it to the list
        for (i = 0; i < MAX_ENTRIES; i++) {
            if (strcmp(entries[i].date, "") == 0) {
                strcpy(entries[i].entry, buffer);
                break;
            }
        }

        // If the list is full, discard the oldest entry
        if (i == MAX_ENTRIES) {
            for (j = 0; j < MAX_ENTRIES - 1; j++) {
                entries[j].entry[0] = '\0';
            }
        }
    }

    // Write the diary entries back to the client
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strlen(entries[i].entry) > 0) {
            write(conn_sock, entries[i].entry, strlen(entries[i].entry));
        }
    }

    // Close the sockets
    close(sock);
    close(conn_sock);

    return 0;
}