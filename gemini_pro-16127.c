//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define IMAP_PORT 143

int main(int argc, char **argv)
{
    if (argc < 3)
    {
        fprintf(stderr, "Usage: %s <server> <username> [<password>]\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *server = argv[1];
    char *username = argv[2];
    char *password = argc > 3 ? argv[3] : NULL;

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1)
    {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the server
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(IMAP_PORT);
    addr.sin_addr.s_addr = inet_addr(server);
    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) == -1)
    {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Read the welcome message
    char buf[1024];
    if (recv(sock, buf, sizeof(buf), 0) == -1)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Authenticate with the server
    sprintf(buf, "A001 LOGIN %s %s\r\n", username, password);
    if (send(sock, buf, strlen(buf), 0) == -1)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    // Read the response
    if (recv(sock, buf, sizeof(buf), 0) == -1)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check if the authentication was successful
    if (strncmp(buf, "A001 OK", 6) != 0)
    {
        fprintf(stderr, "Authentication failed: %s\n", buf);
        return EXIT_FAILURE;
    }

    // Select the INBOX folder
    sprintf(buf, "A002 SELECT INBOX\r\n");
    if (send(sock, buf, strlen(buf), 0) == -1)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    // Read the response
    if (recv(sock, buf, sizeof(buf), 0) == -1)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check if the folder was selected successfully
    if (strncmp(buf, "A002 OK", 6) != 0)
    {
        fprintf(stderr, "Failed to select INBOX folder: %s\n", buf);
        return EXIT_FAILURE;
    }

    // Fetch the message list
    sprintf(buf, "A003 FETCH 1:* (FLAGS UID BODY[HEADER.FIELDS (FROM)])\r\n");
    if (send(sock, buf, strlen(buf), 0) == -1)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    // Read the response
    while (1)
    {
        if (recv(sock, buf, sizeof(buf), 0) == -1)
        {
            perror("recv");
            return EXIT_FAILURE;
        }

        if (strncmp(buf, "A003 OK", 6) == 0)
        {
            break;
        }
    }

    // Parse the message list
    char *msg_list = buf + 6;
    char *msg_end = strchr(msg_list, '\n');
    while (msg_list < msg_end)
    {
        char *msg_id = msg_list;
        char *msg_flags = strchr(msg_list, ' ');
        char *msg_uid = strchr(msg_flags, ' ');
        char *msg_body = strchr(msg_uid, ' ');

        // Print the message headers
        printf("Message %s\n", msg_id);
        printf("  Flags: %s\n", msg_flags);
        printf("  UID: %s\n", msg_uid);
        printf("  From: %s\n", msg_body);

        // Move to the next message
        msg_list = msg_end + 1;
        msg_end = strchr(msg_list, '\n');
    }

    // Logout from the server
    sprintf(buf, "A004 LOGOUT\r\n");
    if (send(sock, buf, strlen(buf), 0) == -1)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    // Read the response
    if (recv(sock, buf, sizeof(buf), 0) == -1)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Close the socket
    close(sock);

    return EXIT_SUCCESS;
}