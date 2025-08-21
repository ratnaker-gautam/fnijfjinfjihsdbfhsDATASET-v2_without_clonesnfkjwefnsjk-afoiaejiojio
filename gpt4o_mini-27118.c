//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

#define MAX_URLS 100
#define MAX_URL_LENGTH 2048

typedef struct {
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];
} UrlData;

void* sanitize_url(void* arg) {
    UrlData* data = (UrlData*)arg;
    char* url = data->url;
    char* sanitized = data->sanitized_url;
    size_t j = 0;

    // Sanitize the URL by allowing only valid characters
    for (size_t i = 0; url[i] != '\0' && i < MAX_URL_LENGTH; i++) {
        if (isalnum(url[i]) || url[i] == '-' || url[i] == '_' || url[i] == '.' || url[i] == '~' ||
            url[i] == ':' || url[i] == '/' || url[i] == '?' || url[i] == '#' || 
            url[i] == '[' || url[i] == ']' || url[i] == '@' || url[i] == '!' || 
            url[i] == '$' || url[i] == '&' || url[i] == '\'' || url[i] == '(' || 
            url[i] == ')' || url[i] == '*' || url[i] == '+' || url[i] == ',' || 
            url[i] == ';' || url[i] == '=' ) {
            
            sanitized[j++] = url[i];
        } else {
            sanitized[j++] = '%'; // Use percent encoding for invalid characters
            sprintf(sanitized + j, "%02X", (unsigned char)url[i]); // Encode character
            j += 2;
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized URL
    
    return NULL;
}

int main() {
    pthread_t threads[MAX_URLS];
    UrlData url_data[MAX_URLS];
    int url_count = 0;

    printf("Enter up to %d URLs (type 'exit' to finish):\n", MAX_URLS);
    
    while (url_count < MAX_URLS) {
        printf("URL %d: ", url_count + 1);

        char input_url[MAX_URL_LENGTH];
        fgets(input_url, sizeof(input_url), stdin);
        
        // Remove newline character
        size_t len = strlen(input_url);
        if (len > 0 && input_url[len - 1] == '\n') {
            input_url[len - 1] = '\0';
        }
        
        // Exit condition
        if (strcmp(input_url, "exit") == 0) {
            break;
        }

        // Store the URL for processing
        strncpy(url_data[url_count].url, input_url, MAX_URL_LENGTH);
        
        // Create a thread for sanitizing the URL
        if (pthread_create(&threads[url_count], NULL, sanitize_url, &url_data[url_count]) != 0) {
            fprintf(stderr, "Error creating thread for URL: %s\n", input_url);
            continue;
        }

        url_count++;
    }

    // Wait for all threads to finish
    for (int i = 0; i < url_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nSanitized URLs:\n");
    for (int i = 0; i < url_count; i++) {
        printf("Original: %s\nSanitized: %s\n", url_data[i].url, url_data[i].sanitized_url);
    }

    return 0;
}