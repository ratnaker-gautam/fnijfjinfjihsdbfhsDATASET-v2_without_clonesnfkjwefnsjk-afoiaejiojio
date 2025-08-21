//GEMINI-pro DATASET v1.0 Category: Networking ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// The Case of the Purloined Pixels

// Watson's report on the pixelated mystery
char *watson =
    "My dear Holmes, I have examined the pixels, and they reveal a hidden message:\n"
    "FLAG{pixels_hold_the_key}";

// Holmes's investigation
int main() {
    // Establish a connection with Watson
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("My dear Watson, our investigation has met with a snag.");
        return 1;
    }

    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(221);
    server_address.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        printf("The connection to Watson is broken.");
        return 1;
    }

    // Receive Watson's report
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    recv(server_socket, buffer, sizeof(buffer), 0);

    // Analyze the pixels
    char *pixels = strstr(buffer, "pixels:");
    if (pixels == NULL) {
        printf("Elementary, my dear Watson. Watson's report lacks the pixels.");
        return 1;
    }

    int n = strlen(pixels) - 7;
    char pixels_arr[n];
    memset(pixels_arr, 0, sizeof(pixels_arr));
    strncpy(pixels_arr, pixels + 7, n);

    // Decipher the message
    char decoded_message[1024];
    memset(decoded_message, 0, sizeof(decoded_message));
    for (int i = 0; i < n; i++) {
        decoded_message[i] = pixels_arr[i] ^ 'H';
    }

    // Present the solution
    printf("Watson's message, decrypted: %s", decoded_message);

    // Close the connection
    close(server_socket);

    return 0;
}