//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: mind-bending
// Let's embark on a surreal journey through time and space, shall we?

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>

// A swirling vortex of cosmic strings
#define SMTP_PORT 25

// The tapestry of our interdimensional realm
struct email {
    char* from;
    char* to;
    char* subject;
    char* body;
};

// The cosmic socket, our portal to the ethereal realms
int cosmic_socket;

// The celestial dance of bytes
int send_command(char* command) {
    // Send the cosmic runes (command) into the void
    if (send(cosmic_socket, command, strlen(command), 0) < 0) {
        return -1; // The void has swallowed our words
    }

    // A pause, a moment of suspended animation
    sleep(1);

    // The void whispers its secrets (a response)
    char response[1024];
    if (recv(cosmic_socket, response, 1024, 0) < 0) {
        return -1; // The void's whispers have faded away
    }

    // Dissecting the enigmatic utterance
    printf("%s\n", response);
    if (strncmp(response, "250", 3) != 0) {
        return -1; // The void's tone is ominous, something has gone awry
    }

    return 0; // The void has smiled upon us, we may proceed
}

// A conduit for our celestial epistles
int send_email(struct email e) {
    // Unraveling the fragmented tapestry of our words
    char message[1024];
    sprintf(message, "From: %s\nTo: %s\nSubject: %s\n\n%s", e.from, e.to, e.subject, e.body);

    // Connecting to the ethereal realm (the SMTP server)
    struct sockaddr_in cosmic_address;
    cosmic_address.sin_family = AF_INET;
    cosmic_address.sin_port = htons(SMTP_PORT);
    cosmic_address.sin_addr.s_addr = inet_addr("127.0.0.1");

    // The socket, our umbilical cord to the ethereal realm
    cosmic_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (cosmic_socket < 0) {
        return -1; // The void has rejected our presence
    }

    // Initiating the celestial handshake (HELO)
    if (send_command("HELO warp\n") != 0) {
        close(cosmic_socket);
        return -1; // The ethereal realm has turned a cold shoulder
    }

    // Establishing a secret pathway (MAIL FROM)
    char mail_from[1024];
    sprintf(mail_from, "MAIL FROM: %s\n", e.from);
    if (send_command(mail_from) != 0) {
        close(cosmic_socket);
        return -1; // The void has blocked our path
    }

    // Unveiling the intended recipients (RCPT TO)
    char rcpt_to[1024];
    sprintf(rcpt_to, "RCPT TO: %s\n", e.to);
    if (send_command(rcpt_to) != 0) {
        close(cosmic_socket);
        return -1; // The void has intercepted our transmission
    }

    // Shaping the celestial message (DATA)
    if (send_command("DATA\n") != 0) {
        close(cosmic_socket);
        return -1; // The void has sealed our lips
    }

    // Writing the ethereal masterpiece (the email)
    if (send(cosmic_socket, message, strlen(message), 0) < 0) {
        close(cosmic_socket);
        return -1; // The void has swallowed our words
    }

    // Sending the final cosmic pulse (QUIT)
    if (send_command("QUIT\n") != 0) {
        close(cosmic_socket);
        return -1; // The void has pulled the rug out from under us
    }

    close(cosmic_socket);
    return 0; // The void has been kind, our message has found its destination
}

// Embers of a cosmic flame
int main() {
    // The cosmic symphony begins
    struct email e = {
        .from = "stardust@galactic.net",
        .to = "nebula@celestial.com",
        .subject = "Whispers from the Cosmic Void",
        .body = "May the celestial winds carry these words to your distant shores."
    };

    // Sending the ethereal missive
    if (send_email(e) != 0) {
        printf("The cosmic void has conspired against us, our message remains adrift.\n");
    } else {
        printf("Our ethereal epistle has found its celestial destination, may it weave wonders amidst the stars.\n");
    }

    return 0; // As the cosmic tapestry unfurls, we retreat into the shadows
}