//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

typedef struct {
    int room_id;
    int guest_id;
    char name[50];
    char email[50];
} guest_info_t;

typedef struct {
    int hotel_id;
    int num_guests;
    guest_info_t guests[10];
} hotel_info_t;

int main() {
    int sock, conn_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    hotel_info_t hotel;

    // Create the hotel database
    hotel.hotel_id = 1;
    hotel.num_guests = 0;
    for (int i = 0; i < 10; i++) {
        guest_info_t *guest = &hotel.guests[i];
        guest->room_id = i + 1;
        guest->guest_id = i + 1;
        strcpy(guest->name, "Guest");
        strcpy(guest->email, "guest@example.com");
    }

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Bind the server socket
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((conn_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            perror("accept failed");
            continue;
        }

        // Read the guest information from the client
        char buffer[1024];
        int bytes_read = read(conn_sock, buffer, 1024);
        if (bytes_read < 0) {
            perror("read failed");
            close(conn_sock);
            continue;
        }

        // Parse the guest information
        guest_info_t *guest = (guest_info_t *)buffer;
        hotel.num_guests++;
        for (int i = 0; i < hotel.num_guests; i++) {
            if (strcmp(guest->name, hotel.guests[i].name) == 0) {
                hotel.guests[i].room_id = guest->room_id;
                break;
            }
        }

        // Write the updated hotel information back to the client
        char *message = "OK";
        int bytes_written = write(conn_sock, message, strlen(message));
        if (bytes_written < 0) {
            perror("write failed");
            close(conn_sock);
        }

        close(conn_sock);
    }

    return 0;
}