//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Mock functions to simulate browser plugin framework
typedef struct {
    char *url;
} BrowserEvent;

void on_page_load(BrowserEvent *event) {
    if (strcmp(event->url, "http://example.com") == 0) {
        printf("Injecting greeting into %s\n", event->url);
        inject_greeting();
    }
}

void inject_greeting() {
    const char *greeting_script = "var greetingDiv = document.createElement('div');"
                                  "greetingDiv.innerHTML = 'Hello, World! Welcome to Example.com!';"
                                  "greetingDiv.style.position = 'fixed';"
                                  "greetingDiv.style.top = '10px';"
                                  "greetingDiv.style.right = '10px';"
                                  "greetingDiv.style.backgroundColor = 'yellow';"
                                  "greetingDiv.style.padding = '10px';"
                                  "document.body.appendChild(greetingDiv);";
    
    // Mock execution of JavaScript in a browser context
    execute_js(greeting_script);
}

// Mock function to execute JavaScript in a browser
void execute_js(const char *script) {
    printf("Executing JavaScript: \n%s\n", script);
}

// Function to simulate the browser event loop
void browser_event_loop() {
    BrowserEvent events[] = {
        {"http://example.com"},
        {"http://another.com"},
        {"http://example.com"},
    };

    for (int i = 0; i < sizeof(events)/sizeof(BrowserEvent); i++) {
        on_page_load(&events[i]);
        sleep(1); // Simulate delay for events
    }
}

int main() {
    printf("Starting Browser Plugin...\n");
    browser_event_loop();
    printf("Browser Plugin finished execution.\n");
    return 0;
}