//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_FILENAME 256
#define MAX_BUFFER 1024

void whisper_to_server(int sockfd, const char* message) {
    send(sockfd, message, strlen(message), 0);
}

void listen_to_response(int sockfd) {
    char buffer[MAX_BUFFER];
    int bytes_received;

    while ((bytes_received = recv(sockfd, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytes_received] = '\0'; // Null-terminate the string
        printf("%s", buffer); // Print server response
    }
}

void connect_to_heart(int sockfd) {
    char *greeting = "Ah, a connection! Let us exchange whispers of love...";
    whisper_to_server(sockfd, greeting);
}

void send_file_to_server(int sockfd, const char* filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Alas, the cherished file %s cannot be found!\n", filename);
        return;
    }

    char buffer[MAX_BUFFER];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        send(sockfd, buffer, bytes_read, 0);
    }

    fclose(file);
    printf("Our beloved %s has flown to the server's embrace.\n", filename);
}

void ask_for_file_from_server(int sockfd, const char *filename) {
    char request[MAX_FILENAME + 16];
    snprintf(request, sizeof(request), "RETR %s\n", filename);
    whisper_to_server(sockfd, request);

    printf("Longing for the file %s...\n", filename);
}

void tender_goodbye(int sockfd) {
    char *farewell = "Farewell, my dear server. Until we meet again...";
    whisper_to_server(sockfd, farewell);
    close(sockfd);
}

int main() {
    char *server_ip = "127.0.0.1"; // The server's heart
    int port = 21; // The love letter's port, often guarded

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        fprintf(stderr, "Oh dear, the connection to love has faltered...\n");
        return EXIT_FAILURE;
    }

    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);
    server_address.sin_addr.s_addr = inet_addr(server_ip);

    if (connect(sockfd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        fprintf(stderr, "Alas! The heart may not connect to the soul.\n");
        close(sockfd);
        return EXIT_FAILURE;
    }

    connect_to_heart(sockfd);
    listen_to_response(sockfd);

    char choice;
    char filename[MAX_FILENAME];

    do {
        printf("\nWould you like to (S)end a file or (R)equest a file? (Q to quit): ");
        scanf(" %c", &choice);

        if (choice == 'S' || choice == 's') {
            printf("What is the name of the file you wish to send? ");
            scanf("%s", filename);
            send_file_to_server(sockfd, filename);
        } else if (choice == 'R' || choice == 'r') {
            printf("What is the name of the file you wish to request? ");
            scanf("%s", filename);
            ask_for_file_from_server(sockfd, filename);
        } else if (choice == 'Q' || choice == 'q') {
            tender_goodbye(sockfd);
        } else {
            printf("A curious choice, but perhaps it is best to try again.\n");
        }

        listen_to_response(sockfd);
        
    } while (choice != 'Q' && choice != 'q');

    return EXIT_SUCCESS;
}