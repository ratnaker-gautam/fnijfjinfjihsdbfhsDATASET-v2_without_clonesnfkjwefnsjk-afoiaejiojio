//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAIL_LENGTH 256
#define MAX_SUBJECT_LENGTH 256
#define MAX_BODY_LENGTH 1024

void display_welcome_message() {
    printf("🎉🎊 Welcome to the Cheerful C Email Client! 🎊🎉\n");
    printf("Please follow the prompts to send your email! 🌈\n\n");
}

void get_email_input(char* email, char* subject, char* body) {
    printf("✉️ Enter the recipient's email address: ");
    fgets(email, MAX_EMAIL_LENGTH, stdin);
    email[strcspn(email, "\n")] = 0; // Remove newline character

    printf("📝 Enter the subject of your email: ");
    fgets(subject, MAX_SUBJECT_LENGTH, stdin);
    subject[strcspn(subject, "\n")] = 0; // Remove newline character

    printf("🗒️ Enter the body of your email (end with 'END'): \n");
    fgets(body, MAX_BODY_LENGTH, stdin);
    
    // Continue reading until 'END' is found
    while (strstr(body, "END") == NULL) {
        printf("👉 Add more lines (or type 'END' to finish): \n");
        char buffer[512];
        fgets(buffer, sizeof(buffer), stdin);
        if (strstr(buffer, "END") != NULL) {
            break;
        }
        strncat(body, buffer, MAX_BODY_LENGTH - strlen(body) - 1);
    }
    
    // Replace 'END' string with stop
    char* end_pos = strstr(body, "END");
    if (end_pos != NULL) {
        *end_pos = '\0';  // Null-terminate to remove "END"
    }
}

void send_email(const char* email, const char* subject, const char* body) {
    printf("\n🚀 Sending your email...\n\n");
    printf("To: %s\n", email);
    printf("Subject: %s\n", subject);
    printf("Body:\n%s\n", body);
    printf("\n🎉 Your email has been sent successfully! 🎉\n");
}

int main() {
    char email[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];

    display_welcome_message();

    get_email_input(email, subject, body);

    send_email(email, subject, body);

    printf("👍 Thank you for using the Cheerful C Email Client! Have a wonderful day! 🌈\n");

    return 0;
}