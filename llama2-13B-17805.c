//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <ncurses.h>

#define PORT 25
#define MAX_LENGTH 1024

struct email {
    char *from;
    char *to;
    char *subject;
    char *body;
};

int main(void) {
    int sock;
    struct email email;
    char buffer[MAX_LENGTH];

    // Initialize ncurses
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);

    // Connect to the server
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };
    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Wait for incoming messages
    while (1) {
        // Fill the buffer with incoming data
        recv(sock, buffer, MAX_LENGTH, 0);

        // Parse the email header
        char *p = buffer;
        char *from = NULL;
        char *to = NULL;
        char *subject = NULL;
        char *body = NULL;
        while (*p != '\0') {
            if (strcmp(p, "From:") == 0) {
                from = p + 4;
            } else if (strcmp(p, "To:") == 0) {
                to = p + 4;
            } else if (strcmp(p, "Subject:") == 0) {
                subject = p + 7;
            } else if (strcmp(p, "Body:") == 0) {
                body = p + 5;
            }
            p += strcspn(p, "\r\n") + 1;
        }

        // Print the email header
        printf("Received email from %s to %s with subject %s and body %s\n",
            from, to, subject, body);

        // Print a newline to move to the next email
        printf("\n");
    }

    // Close the socket and clean up
    close(sock);
    endwin();
    return 0;
}