//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

void generate_random_color(char *color) {
    // Generate a random hex color
    sprintf(color, "#%06X", rand() % 0xFFFFFF);
}

void send_html_response() {
    // Send the HTTP header
    printf("Content-Type: text/html\n\n");
    printf("<!DOCTYPE html>\n");
    printf("<html>\n");
    printf("<head>\n");
    printf("<title>Random Background Color</title>\n");
    printf("</head>\n");
    printf("<body>\n");
    printf("<h1>Click below to change the background color!</h1>\n");
    printf("<button onclick=\"changeColor()\">Change Color</button>\n");
    printf("<script>\n");
    
    // Add JavaScript to communicate with the backend
    printf("function changeColor() {\n");
    printf("  fetch('/cgi-bin/change_color.cgi')\n");
    printf("    .then(response => response.text())\n");
    printf("    .then(color => {\n");
    printf("      document.body.style.backgroundColor = color;\n");
    printf("    });\n");
    printf("}\n");
    
    printf("</script>\n");
    printf("</body>\n");
    printf("</html>\n");
}

int main() {
    char *method = getenv("REQUEST_METHOD");
    srand(time(NULL));

    // Check if the request is a GET method
    if (method != NULL && strcmp(method, "GET") == 0) {
        char color[8];
        generate_random_color(color);  // Generate the random color
        printf("Content-Type: text/plain\n\n");
        printf("%s", color);  // Output the color code to the browser
    } else {
        // If not GET, send the HTML
        send_html_response();
    }
    return 0;
}