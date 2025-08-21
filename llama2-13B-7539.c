//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define DRONE_COUNT 5
#define MAX_MESSAGE_LENGTH 1024

struct drone {
    int sock;
    char name[20];
    char status[20];
};

struct message {
    char type[10];
    char data[MAX_MESSAGE_LENGTH];
};

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Create a drone array
    struct drone drones[DRONE_COUNT];

    for (int i = 0; i < DRONE_COUNT; i++) {
        drones[i].sock = socket(AF_INET, SOCK_STREAM, 0);
        if (drones[i].sock < 0) {
            perror("socket failed");
            exit(1);
        }
        printf("Drone %d is online\n", i + 1);
    }

    // Start the drone loop
    for (int i = 0; i < DRONE_COUNT; i++) {
        // Send a heartbeat message to the drone
        struct message msg = {
            .type = "heartbeat",
            .data = "Drone is online"
        };
        send(drones[i].sock, &msg, sizeof(msg), 0);

        // Receive a message from the drone
        struct message recv_msg;
        recv(drones[i].sock, &recv_msg, sizeof(recv_msg), 0);

        // Print the received message
        printf("Drone %d says: %s\n", i + 1, recv_msg.data);
    }

    // Send a command to all drones
    struct message cmd = {
        .type = "command",
        .data = "Search for survivors"
    };
    send(sock, &cmd, sizeof(cmd), 0);

    // Receive a response from all drones
    struct message recv_cmd;
    for (int i = 0; i < DRONE_COUNT; i++) {
        recv(drones[i].sock, &recv_cmd, sizeof(recv_cmd), 0);
        printf("Drone %d responds: %s\n", i + 1, recv_cmd.data);
    }

    // Close the sockets
    for (int i = 0; i < DRONE_COUNT; i++) {
        close(drones[i].sock);
    }
    close(sock);

    return 0;
}