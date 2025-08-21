//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define IMAP_PORT 143

static bool connect_to_server(const char *server, int port) {
    struct sockaddr_in server_addr;

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(server);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return false;
    }

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        close(sock);
        return false;
    }

    return true;
}

static bool login(int sock, const char *username, const char *password) {
    char buffer[4096];

    snprintf(buffer, sizeof(buffer), "A001 LOGIN %s %s\r\n", username, password);
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return false;
    }

    if (recv(sock, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return false;
    }

    if (strncmp(buffer, "A001 OK LOGIN successful", 23) != 0) {
        fprintf(stderr, "Login failed: %s", buffer);
        return false;
    }

    return true;
}

static bool list_mailboxes(int sock) {
    char buffer[4096];

    snprintf(buffer, sizeof(buffer), "A002 LIST \"\" *\r\n");
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return false;
    }

    if (recv(sock, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return false;
    }

    if (strncmp(buffer, "A002 OK LIST successful", 23) != 0) {
        fprintf(stderr, "List mailboxes failed: %s", buffer);
        return false;
    }

    printf("Mailboxes:\n");
    while (true) {
        if (recv(sock, buffer, sizeof(buffer), 0) < 0) {
            perror("recv");
            return false;
        }

        if (strncmp(buffer, "A002 NIL", 8) == 0) {
            break;
        }

        printf("  %s\n", buffer);
    }

    return true;
}

static bool select_mailbox(int sock, const char *mailbox) {
    char buffer[4096];

    snprintf(buffer, sizeof(buffer), "A003 SELECT %s\r\n", mailbox);
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return false;
    }

    if (recv(sock, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return false;
    }

    if (strncmp(buffer, "A003 OK SELECT successful", 25) != 0) {
        fprintf(stderr, "Select mailbox failed: %s", buffer);
        return false;
    }

    return true;
}

static bool fetch_message(int sock, int message_id) {
    char buffer[4096];

    snprintf(buffer, sizeof(buffer), "A004 FETCH %d BODY[HEADER]\r\n", message_id);
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return false;
    }

    if (recv(sock, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return false;
    }

    if (strncmp(buffer, "A004 OK FETCH successful", 25) != 0) {
        fprintf(stderr, "Fetch message failed: %s", buffer);
        return false;
    }

    printf("Message:\n");
    while (true) {
        if (recv(sock, buffer, sizeof(buffer), 0) < 0) {
            perror("recv");
            return false;
        }

        if (strncmp(buffer, "A004 NIL", 8) == 0) {
            break;
        }

        printf("  %s\n", buffer);
    }

    return true;
}

static bool logout(int sock) {
    char buffer[4096];

    snprintf(buffer, sizeof(buffer), "A005 LOGOUT\r\n");
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return false;
    }

    if (recv(sock, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return false;
    }

    if (strncmp(buffer, "A005 OK LOGOUT successful", 25) != 0) {
        fprintf(stderr, "Logout failed: %s", buffer);
        return false;
    }

    close(sock);
    return true;
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <server> <username> <password>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *server = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    int sock = connect_to_server(server, IMAP_PORT);
    if (!sock) {
        return EXIT_FAILURE;
    }

    if (!login(sock, username, password)) {
        return EXIT_FAILURE;
    }

    if (!list_mailboxes(sock)) {
        return EXIT_FAILURE;
    }

    if (!select_mailbox(sock, "INBOX")) {
        return EXIT_FAILURE;
    }

    if (!fetch_message(sock, 1)) {
        return EXIT_FAILURE;
    }

    if (!logout(sock)) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}