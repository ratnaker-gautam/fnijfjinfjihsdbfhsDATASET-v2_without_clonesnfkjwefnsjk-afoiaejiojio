//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_MESSAGE_LENGTH 512
#define MAX_RECIPIENTS 10

struct recipient {
    char name[50];
    char email[50];
};

struct message {
    char subject[50];
    char body[50];
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    struct message message;
    struct recipient recipients[MAX_RECIPIENTS];

    // Initialize server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Initialize message and recipients
    message.subject[0] = '\0';
    message.body[0] = '\0';
    for (int i = 0; i < MAX_RECIPIENTS; i++) {
        recipients[i].name[0] = '\0';
        recipients[i].email[0] = '\0';
    }

    // Start the email client
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == 0) {
        printf("Connected to the email server! Please enter the recipients and message below.\n");

        // Get the recipients and message
        for (int i = 0; i < MAX_RECIPIENTS; i++) {
            printf("Enter recipient %d's name and email: ", i + 1);
            fgets(recipients[i].name, 50, stdin);
            fgets(recipients[i].email, 50, stdin);
        }

        printf("Enter the message subject and body: ");
        fgets(message.subject, 50, stdin);
        fgets(message.body, 50, stdin);

        // Send the email
        send(sock, message.subject, strlen(message.subject), 0);
        send(sock, message.body, strlen(message.body), 0);

        // Send the recipients
        for (int i = 0; i < MAX_RECIPIENTS; i++) {
            send(sock, recipients[i].name, strlen(recipients[i].name), 0);
            send(sock, recipients[i].email, strlen(recipients[i].email), 0);
        }

        printf("Email sent! Connection closed.\n");
    } else {
        perror("Connection failed");
    }

    close(sock);
    return 0;
}