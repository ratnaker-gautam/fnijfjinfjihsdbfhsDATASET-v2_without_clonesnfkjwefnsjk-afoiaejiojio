//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <semaphore.h>

#define PORT 8080
#define QUEUE_SIZE 10

struct hotel_info {
    int id;
    char name[50];
    char address[100];
    int num_rooms;
    int num_guests;
};

struct room_info {
    int id;
    int num_guests;
    int available;
};

struct guest_info {
    int id;
    char name[50];
    char email[50];
    int check_in_time;
    int check_out_time;
};

int main() {
    int sock;
    struct hotel_info hotel;
    struct room_info room;
    struct guest_info guest;
    char buffer[1024];

    // Create hotel socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set hotel information
    hotel.id = 1;
    strcpy(hotel.name, "Hotel 1");
    strcpy(hotel.address, "123 Main St");
    hotel.num_rooms = 10;
    hotel.num_guests = 0;

    // Create room socket
    int room_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (room_sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set room information
    room.id = 1;
    room.num_guests = 0;
    room.available = 1;

    // Create guest socket
    int guest_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (guest_sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set guest information
    guest.id = 1;
    strcpy(guest.name, "John Doe");
    strcpy(guest.email, "johndoe@example.com");
    guest.check_in_time = time(NULL);
    guest.check_out_time = 0;

    // Start hotel server
    if (listen(sock, 5) < 0) {
        perror("listen failed");
        exit(1);
    }

    // Start room server
    if (listen(room_sock, 5) < 0) {
        perror("listen failed");
        exit(1);
    }

    // Start guest server
    if (listen(guest_sock, 5) < 0) {
        perror("listen failed");
        exit(1);
    }

    // Handle client requests
    while (1) {
        // Handle hotel requests
        if (accept(sock, (struct sockaddr *)NULL, NULL) < 0) {
            perror("accept failed");
            exit(1);
        }
        read(sock, buffer, 1024);
        printf("Hotel request: %s\n", buffer);

        // Handle room requests
        if (accept(room_sock, (struct sockaddr *)NULL, NULL) < 0) {
            perror("accept failed");
            exit(1);
        }
        read(room_sock, buffer, 1024);
        printf("Room request: %s\n", buffer);

        // Handle guest requests
        if (accept(guest_sock, (struct sockaddr *)NULL, NULL) < 0) {
            perror("accept failed");
            exit(1);
        }
        read(guest_sock, buffer, 1024);
        printf("Guest request: %s\n", buffer);

        // Handle check-in and check-out requests
        if (strcmp(buffer, "check-in") == 0) {
            guest.check_in_time = time(NULL);
            send(guest_sock, "Check-in successful!", 13, 0);
        } else if (strcmp(buffer, "check-out") == 0) {
            guest.check_out_time = time(NULL);
            send(guest_sock, "Check-out successful!", 13, 0);
        }
    }

    // Clean up
    close(sock);
    close(room_sock);
    close(guest_sock);
    return 0;
}