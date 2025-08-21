//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define MAX_SANITIZED_LENGTH 2048

void display_intro() {
    printf("Welcome to the Cryptic C URL Sanitizer!\n");
    printf("This magical program will cleanse your URLs of impurity. Buckle up!\n");
    printf("----------------------------------------------------------\n");
}

int is_valid_character(char c) {
    return isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || c == ':' || c == '/' || c == '?' || c == '&' 
        || c == '=' || c == '#' || c == '+' || c == ',' || c == ';';
}

void url_encode_char(char c, char *output, int *index) {
    sprintf(output + (*index), "%%%02X", (unsigned char)c);
    *index += 3; 
}

void sanitize_url(const char *input, char *output) {
    int index = 0;
    int i;
    
    for (i = 0; i < strlen(input); ++i) {
        char c = input[i];
        if (is_valid_character(c)) {
            output[index++] = c;
        } else {
            url_encode_char(c, output, &index);
        }
    }
    output[index] = '\0'; 
}

void convert_and_sanitize(const char *input) {
    char *sanitized_url = (char *)malloc(MAX_SANITIZED_LENGTH);
    if (!sanitized_url) {
        fprintf(stderr, "Memory allocation failed!\n");
        return;
    }
    
    sanitize_url(input, sanitized_url);
    printf("Sanitized URL: %s\n", sanitized_url);
    
    free(sanitized_url);
}

void get_input_url(char *url_buffer) {
    printf("Please enter the URL to sanitize (max %d characters): ", MAX_URL_LENGTH);
    if (fgets(url_buffer, MAX_URL_LENGTH, stdin)) {
        size_t len = strlen(url_buffer);
        if (len > 0 && url_buffer[len - 1] == '\n') {
            url_buffer[len - 1] = '\0';
        }
    }
}

int main() {
    char url_buffer[MAX_URL_LENGTH];

    display_intro();
    get_input_url(url_buffer);
    
    convert_and_sanitize(url_buffer);

    printf("Thank you for using the Cryptic C URL Sanitizer!\n");
    return 0;
}