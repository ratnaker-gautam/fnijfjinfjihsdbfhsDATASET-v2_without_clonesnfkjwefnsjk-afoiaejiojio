//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PASSWORD_LENGTH 32
#define MAX_PASSWORD_COUNT 100

typedef struct {
    char password[MAX_PASSWORD_LENGTH + 1];
    int length;
} Password;

typedef struct {
    Password passwords[MAX_PASSWORD_COUNT];
    int count;
} PasswordGenerator;

void generate_password(PasswordGenerator* generator) {
    int i;
    for (i = 0; i < generator->count; i++) {
        char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+~`|}{[]\:;?><,./-=";
        int charset_length = strlen(charset);
        int password_length = rand() % MAX_PASSWORD_LENGTH + 8;
        Password* password = &generator->passwords[i];
        password->length = password_length;
        strncpy(password->password, "", password_length);
        int j;
        for (j = 0; j < password_length; j++) {
            password->password[j] = charset[rand() % charset_length];
        }
        password->password[password_length] = '\0';
    }
}

bool save_passwords_to_file(PasswordGenerator* generator, const char* filename) {
    FILE* file;
    file = fopen(filename, "w");
    if (file == NULL) {
        return false;
    }
    int i;
    for (i = 0; i < generator->count; i++) {
        Password* password = &generator->passwords[i];
        fprintf(file, "%s\n", password->password);
    }
    fclose(file);
    return true;
}

int main() {
    srand(time(NULL));
    PasswordGenerator generator;
    generator.count = MAX_PASSWORD_COUNT;
    generate_password(&generator);
    char filename[MAX_PASSWORD_LENGTH + 1];
    printf("Enter filename to save passwords to: ");
    scanf("%s", filename);
    if (save_passwords_to_file(&generator, filename)) {
        printf("Passwords saved to file %s\n", filename);
    } else {
        printf("Failed to save passwords to file\n");
    }
    return 0;
}