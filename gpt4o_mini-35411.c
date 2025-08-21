//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to display a cheerful welcome message
void display_welcome() {
    printf("🌈 Welcome to the Happy Email Client! 🌈\n");
    printf("Let's brighten someone's day with a lovely email.\n\n");
}

// Function to send an email (placeholder for actual email sending functionality)
void send_email(const char *to, const char *subject, const char *body) {
    // Simulate sending email
    printf("✨ Sending your email... ✨\n");
    printf("To: %s\n", to);
    printf("Subject: %s\n", subject);
    printf("Body:\n%s\n", body);
    printf("✅ Your email has been sent successfully! \n\n");
}

// Main function
int main() {
    char to[100];
    char subject[200];
    char body[500];

    // Display welcome message
    display_welcome();

    // Get email recipient
    printf("📧 Who do you want to brighten today? (Enter email address): ");
    fgets(to, sizeof(to), stdin);
    to[strcspn(to, "\n")] = 0; // Remove newline character

    // Get email subject
    printf("✉️ What would you like the subject to be? ");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = 0; // Remove newline character

    // Get email body
    printf("📝 What lovely message do you want to send?\n");
    printf("(You can type up to 500 characters, press Ctrl+D (Linux) when done):\n");
    
    // Read multiple lines until EOF
    body[0] = '\0'; // Initialize body
    char temp[500];
    while (fgets(temp, sizeof(temp), stdin)) {
        strcat(body, temp); // Append lines to body
    }

    // Send the email
    send_email(to, subject, body);

    // Closing message
    printf("🎉 Thanks for using the Happy Email Client! Have a fantastic day! 🎉\n");
    
    return 0;
}