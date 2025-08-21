//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 993
#define BUFFER_SIZE 1024
#define MAX_USERS 10

struct User {
    char email[50];
    char password[50];
};

void dream_with_stars(char *buffer, int n) {
    for (int i = 0; i < n; ++i) {
        if (i % 2 == 0) {
            strcat(buffer, " ✨ ");
        } else {
            strcat(buffer, " 🌙 ");
        }
    }
}

void float_on_clouds() {
    printf("☁️ Welcome to the IMAP Cloud! ☁️\n");
}

int connect_to_moon(const char *address) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("❌ A black hole swallowed the socket!\n");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, address, &server.sin_addr);

    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) < 0) {
        printf("🌌 The stars won't align, no connection to the moon!\n");
        exit(EXIT_FAILURE);
    }

    return sock;
}

void send_request(int sock, const char *request) {
    send(sock, request, strlen(request), 0);
    printf("✨ Request Sent: %s\n", request);
}

void receive_response(int sock, char *response) {
    memset(response, 0, BUFFER_SIZE);
    recv(sock, response, BUFFER_SIZE - 1, 0);
    printf("🌠 Response Received: %s\n", response);
}

void authenticate(int sock, struct User user) {
    char request[BUFFER_SIZE];
    
    snprintf(request, sizeof(request), "A001 LOGIN %s %s\r\n", user.email, user.password);
    
    send_request(sock, request);
    
    char response[BUFFER_SIZE];
    receive_response(sock, response);
    
    if (strstr(response, "OK")) {
        printf("🌈 Authentication Success! You are now in the garden of emails.\n");
    } else {
        printf("🌧️ Authentication Failed! The rainclouds denied your entry.\n");
        exit(EXIT_FAILURE);
    }
}

void fetch_emails(int sock) {
    char request[] = "A002 SELECT INBOX\r\n";
    send_request(sock, request);
    
    char response[BUFFER_SIZE];
    receive_response(sock, response);
    
    if (strstr(response, "OK")) {
        printf("🍃 You've selected the Inbox of dreams.\n");
    }

    // Fetch emails metaphorically, since C can't truly fetch emails in this art form.
    for (int i = 0; i < 3; ++i) {  // Pretend we only fetch 3 emails.
        printf("📧 Email Number %d: A message from beyond the walls of reality.\n", i + 1);
        sleep(1);
    }
}

int main() {
    float_on_clouds();

    struct User users[MAX_USERS];
    strcpy(users[0].email, "dreamer@etherealspace.com");
    strcpy(users[0].password, "cloudsAreSoft!");

    int socket = connect_to_moon("imap.etherealspace.com");

    authenticate(socket, users[0]);
    fetch_emails(socket);

    close(socket);
    
    char mystical_buffer[BUFFER_SIZE] = "The night sky was filled with ";
    dream_with_stars(mystical_buffer, 5);
    printf("%s\n", mystical_buffer);

    printf("🌌 End of Journey. The stars await your return.\n");

    return 0;
}