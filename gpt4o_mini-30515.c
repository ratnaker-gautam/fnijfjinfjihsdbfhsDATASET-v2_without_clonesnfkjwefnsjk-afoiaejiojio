//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define SMTP_PORT 25
#define MAX_RETRIES 3

// The SMTP Client: Making Email Great Again (But Not Too Great)

// A funky way to print messages
void funky_print(const char *message) {
    printf("\n🎉 [SMTP Client]: %s 🎉\n", message);
}

// Function to create a socket and connect to the SMTP server
int connect_to_smtp_server(const char *server_address) {
    int sock;
    struct sockaddr_in serv_addr;

    funky_print("Trying to connect to SMTP server...");

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        funky_print("Oh dear! Could not create socket!");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SMTP_PORT);

    if (inet_pton(AF_INET, server_address, &serv_addr.sin_addr) <= 0) {
        funky_print("Oops! Invalid address or address not supported.");
        exit(EXIT_FAILURE);
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        funky_print("Boo! Connection failed!");
        exit(EXIT_FAILURE);
    }

    funky_print("Connected to SMTP server! 🚀");
    return sock;
}

// Function to send a command to the SMTP server and receive the response
void send_smtp_command(int sock, const char *cmd) {
    char buffer[BUFFER_SIZE];
    send(sock, cmd, strlen(cmd), 0);
    send(sock, "\r\n", 2, 0);
    recv(sock, buffer, BUFFER_SIZE - 1, 0);
    funky_print(buffer);
}

// Main function - All roads lead to this moment!
int main() {
    char *smtp_server = "smtp.example.com"; // Don't forget to change your server!
    char *from = "you@example.com";
    char *to = "friend@example.com";
    char *subject = "Funny Greetings!";
    char *body = "Why did the email cross the road? To get to the other inbox! 😂";

    int sock = connect_to_smtp_server(smtp_server);
    
    // Greet the server
    send_smtp_command(sock, "HELO friendly.smtp.client");
    
    // Authenticate (let's skip the actual authentication for giggles!)
    send_smtp_command(sock, "MAIL FROM:<you@example.com>");
    send_smtp_command(sock, "RCPT TO:<friend@example.com>");
    
    send_smtp_command(sock, "DATA");
    
    // Compose the email - add that pizzazz! 🎨
    char email[BUFFER_SIZE];
    snprintf(email, sizeof(email),
             "Subject: %s\r\n"
             "From: %s\r\n"
             "To: %s\r\n"
             "\r\n"
             "%s\r\n"
             ".",
             subject, from, to, body);
    
    send_smtp_command(sock, email);
    
    send_smtp_command(sock, "QUIT");
    
    funky_print("Email sent successfully! 🎊");
    
    close(sock);
    funky_print("Goodbye from your SMTP Client! See you next time! 👋");
    
    return 0;
}