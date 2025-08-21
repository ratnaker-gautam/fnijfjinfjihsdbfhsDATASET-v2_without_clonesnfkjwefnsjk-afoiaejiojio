//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Set up socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        fprintf(stderr, "Error creating socket\n");
        exit(1);
    }

    // Set up server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        fprintf(stderr, "Error connecting to server\n");
        exit(1);
    }

    // Set up GPIO pins
    int pins[4] = {17, 27, 22, 23};

    // Set up message format
    char message[5] = "0"; // Off
    char message_len = 1; // One character

    // Set up light timers
    struct timespec light_times[4] = {
        {0, 0}, // 0:00
        {7, 0}, // 7:00
        {17, 0}, // 5:00
        {23, 0}, // 11:00
    };

    // Main loop
    while (1) {
        // Receive message from client
        if (recv(socket_fd, message, message_len, 0) < 0) {
            fprintf(stderr, "Error receiving message\n");
            exit(1);
        }

        // Check message format
        if (message[0] == '0') { // Off
            for (int i = 0; i < 4; i++) {
                if (i!= 0) { // Don't turn off first light
                    if (message[1] == '1') { // On
                        write(pins[i], 1, sizeof(int));
                    } else { // Off
                        write(pins[i], 0, sizeof(int));
                    }
                }
            }
        } else if (message[0] == '1') { // On
            for (int i = 0; i < 4; i++) {
                if (message[1] == '1') { // On
                    write(pins[i], 1, sizeof(int));
                } else { // Off
                    write(pins[i], 0, sizeof(int));
                }
            }
        } else { // Invalid message
            fprintf(stderr, "Invalid message\n");
            exit(1);
        }

        // Set up timers
        for (int i = 0; i < 4; i++) {
            if (light_times[i].tv_sec > 0) {
                write(pins[i], 1, sizeof(int));
            } else {
                write(pins[i], 0, sizeof(int));
            }
        }

        // Sleep for one second
        sleep(1);
    }

    return 0;
}