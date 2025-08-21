//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URLS 100
#define MAX_URL_LENGTH 1024

typedef struct {
    char url[MAX_URL_LENGTH];
    void (*callback)(void* data, const char* url);
    void* data;
} UrlHandler;

typedef struct {
    int count;
    UrlHandler handlers[MAX_URLS];
} UrlHandlerManager;

UrlHandlerManager* create_url_handler_manager() {
    UrlHandlerManager* manager = malloc(sizeof(UrlHandlerManager));
    if (manager == NULL) {
        printf("Error: Out of memory\n");
        exit(1);
    }
    manager->count = 0;
    return manager;
}

void register_url_handler(UrlHandlerManager* manager, const char* url, void (*callback)(void* data, const char* url), void* data) {
    if (manager->count >= MAX_URLS) {
        printf("Error: Too many URL handlers\n");
        exit(1);
    }
    strncpy(manager->handlers[manager->count].url, url, MAX_URL_LENGTH);
    manager->handlers[manager->count].callback = callback;
    manager->handlers[manager->count].data = data;
    manager->count++;
}

void unregister_url_handler(UrlHandlerManager* manager, const char* url) {
    int i;
    for (i = 0; i < manager->count; i++) {
        if (strcmp(manager->handlers[i].url, url) == 0) {
            manager->count--;
            while (i < manager->count) {
                manager->handlers[i] = manager->handlers[i+1];
                i++;
            }
            break;
        }
    }
}

void handle_url(UrlHandlerManager* manager, const char* url) {
    int i;
    for (i = 0; i < manager->count; i++) {
        if (strcmp(manager->handlers[i].url, url) == 0) {
            manager->handlers[i].callback(manager->handlers[i].data, url);
            break;
        }
    }
}

void example_callback(void* data, const char* url) {
    printf("URL: %s\n", url);
}

int main() {
    UrlHandlerManager* manager = create_url_handler_manager();
    register_url_handler(manager, "http://example.com", example_callback, NULL);
    handle_url(manager, "http://example.com");
    unregister_url_handler(manager, "http://example.com");
    free(manager);
    return 0;
}