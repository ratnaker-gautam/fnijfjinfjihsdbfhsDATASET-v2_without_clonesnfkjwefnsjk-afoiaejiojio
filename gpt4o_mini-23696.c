//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Function to create a basic HTML file for the plugin
void create_html_file() {
    FILE *file = fopen("browser_plugin.html", "w");
    
    if (file == NULL) {
        perror("Failed to create file");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "<!DOCTYPE html>\n");
    fprintf(file, "<html lang=\"en\">\n");
    fprintf(file, "<head>\n");
    fprintf(file, "    <meta charset=\"UTF-8\">\n");
    fprintf(file, "    <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n");
    fprintf(file, "    <link rel=\"stylesheet\" href=\"style.css\">\n");
    fprintf(file, "    <title>Time Overlay Plugin</title>\n");
    fprintf(file, "</head>\n");
    fprintf(file, "<body>\n");
    fprintf(file, "    <div id=\"overlay\" class=\"draggable\">Current Time: <span id=\"currentTime\"></span></div>\n");
    fprintf(file, "    <script>\n");
    fprintf(file, "        function updateTime() {\n");
    fprintf(file, "            const now = new Date();\n");
    fprintf(file, "            document.getElementById('currentTime').innerText = now.toLocaleTimeString();\n");
    fprintf(file, "        }\n");
    fprintf(file, "        setInterval(updateTime, 1000);\n");
    fprintf(file, "        updateTime();\n");
    fprintf(file, "        dragElement(document.getElementById('overlay'));\n");
    fprintf(file, "\n");
    fprintf(file, "        function dragElement(elmnt) {\n");
    fprintf(file, "            let pos1 = 0, pos2 = 0, pos3 = 0, pos4 = 0;\n");
    fprintf(file, "            if (document.getElementById(elmnt.id + \"header\")) {\n");
    fprintf(file, "                // if present, the header is where you move the DIV from:\n");
    fprintf(file, "                document.getElementById(elmnt.id + \"header\").onmousedown = dragMouseDown;\n");
    fprintf(file, "            } else {\n");
    fprintf(file, "                // otherwise, move the DIV from anywhere inside the DIV:\n");
    fprintf(file, "                elmnt.onmousedown = dragMouseDown;\n");
    fprintf(file, "            }\n");
    fprintf(file, "\n");
    fprintf(file, "            function dragMouseDown(e) {\n");
    fprintf(file, "                e = e || window.event;\n");
    fprintf(file, "                pos3 = e.clientX;\n");
    fprintf(file, "                pos4 = e.clientY;\n");
    fprintf(file, "                document.onmouseup = closeDragElement;\n");
    fprintf(file, "                document.onmousemove = elementDrag;\n");
    fprintf(file, "            }\n");
    fprintf(file, "\n");
    fprintf(file, "            function elementDrag(e) {\n");
    fprintf(file, "                e = e || window.event;\n");
    fprintf(file, "                pos1 = pos3 - e.clientX;\n");
    fprintf(file, "                pos2 = pos4 - e.clientY;\n");
    fprintf(file, "                pos3 = e.clientX;\n");
    fprintf(file, "                pos4 = e.clientY;\n");
    fprintf(file, "                elmnt.style.top = (elmnt.offsetTop - pos2) + \"px\";\n");
    fprintf(file, "                elmnt.style.left = (elmnt.offsetLeft - pos1) + \"px\";\n");
    fprintf(file, "            }\n");
    fprintf(file, "\n");
    fprintf(file, "            function closeDragElement() {\n");
    fprintf(file, "                document.onmouseup = null;\n");
    fprintf(file, "                document.onmousemove = null;\n");
    fprintf(file, "            }\n");
    fprintf(file, "        }\n");
    fprintf(file, "    </script>\n");
    fprintf(file, "</body>\n");
    fprintf(file, "</html>\n");

    fclose(file);
}

// Function to create a basic CSS file to style the overlay
void create_css_file() {
    FILE *file = fopen("style.css", "w");

    if (file == NULL) {
        perror("Failed to create file");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "#overlay {\n");
    fprintf(file, "    position: fixed;\n");
    fprintf(file, "    top: 20px;\n");
    fprintf(file, "    left: 20px;\n");
    fprintf(file, "    background-color: rgba(0, 0, 0, 0.7);\n");
    fprintf(file, "    color: white;\n");
    fprintf(file, "    padding: 10px;\n");
    fprintf(file, "    border-radius: 5px;\n");
    fprintf(file, "    z-index: 9999;\n");
    fprintf(file, "    cursor: move;\n");
    fprintf(file, "}\n");

    fclose(file);
}

int main() {
    create_html_file();
    create_css_file();

    printf("Browser plugin files created:\n");
    printf("- browser_plugin.html\n");
    printf("- style.css\n");

    // Additional instructions can be added based on how to load the HTML in a browser as a plugin.
    // For actual plugin distribution and loading, additional configurations would be required.

    return 0;
}