//Falcon-180B DATASET v1.0 Category: Encryption ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_TEXT_LENGTH 1000

struct {
    char key[MAX_KEY_LENGTH];
    char text[MAX_TEXT_LENGTH];
    char encrypted_text[MAX_TEXT_LENGTH];
} message;

int main() {
    printf("Enter the key: ");
    fgets(message.key, MAX_KEY_LENGTH, stdin);

    printf("Enter the text to encrypt: ");
    fgets(message.text, MAX_TEXT_LENGTH, stdin);

    int key_length = strlen(message.key);
    int text_length = strlen(message.text);

    if (key_length == 0 || text_length == 0) {
        printf("Error: Key and text cannot be empty.\n");
        return 1;
    }

    if (key_length > MAX_KEY_LENGTH) {
        printf("Error: Key is too long.\n");
        return 1;
    }

    if (text_length > MAX_TEXT_LENGTH) {
        printf("Error: Text is too long.\n");
        return 1;
    }

    char *p = message.text;
    char *q = message.encrypted_text;

    while (*p) {
        if (isalpha(*p)) {
            *q = toupper(*p) ^ message.key[0];
            p++;
            q++;
        } else {
            *q = *p;
            p++;
            q++;
        }
    }

    *q = '\0';

    printf("Encrypted text: %s\n", message.encrypted_text);

    return 0;
}