//MISTRAL-7B DATASET v1.0 Category: URL Sanitizer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <curl/curl.h>

#define BUFFER_SIZE 256

void sanitize_url(char *url) {
    CURL *curl;
    CURLcode res;
    struct curl_slist *headers = NULL;
    struct curl_slist *new_header = NULL;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

        // Add custom header to check if the sanitized URL is valid
        new_header = malloc(sizeof(char*) * 30);
        snprintf(new_header, 30, "X-Sanitized-URL: %s", url);
        headers = curl_slist_append(headers, new_header);

        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

        res = curl_easy_perform(curl);

        if (res != CURLE_OK) {
            fprintf(stderr, "URL Sanitization failed: %s\n", curl_easy_strerror(res));
            free_memory(headers);
            curl_easy_cleanup(curl);
            curl_global_cleanup();
            exit(EXIT_FAILURE);
        }

        free_memory(headers);
        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    printf("Sanitized URL: %s\n", url);
}

void free_memory(struct curl_slist *headers) {
    while (headers) {
        struct curl_slist *next = headers->next;
        free(headers->data);
        free(headers);
        headers = next;
    }
}

int main(void) {
    char user_input[BUFFER_SIZE];

    printf("Brave Browser's URL Sanitizer\n");
    printf("Enter a URL to sanitize: ");
    fgets(user_input, BUFFER_SIZE, stdin);

    user_input[strcspn(user_input, "\n")] = '\0'; // Remove newline character

    sanitize_url(user_input);

    return EXIT_SUCCESS;
}