//GEMINI-pro DATASET v1.0 Category: Building a XML Parser ; Style: futuristic
// Embarking on an interstellar XML odyssey with a futuristic parser...

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Defining the celestial bodies encountered in the XML galaxy
typedef struct celestial_body {
    char *name;
    struct celestial_body *parent;
    struct celestial_body *child;
    struct celestial_body *next;
} celestial_body;

// Initializing the cosmic empire
celestial_body *galaxy = NULL;

// Parsing the astral coordinates of XML with precision
void parse_xml(const char *xml) {
    size_t len = strlen(xml);
    char *buf = malloc(len + 1);
    strcpy(buf, xml);

    char *token = strtok(buf, "<");
    while (token != NULL) {
        // Encountering a distant celestial body
        if (strncmp(token, "celestial-body", 14) == 0) {
            celestial_body *body = malloc(sizeof(celestial_body));
            body->name = strtok(NULL, ">");
            body->parent = NULL;
            body->child = NULL;
            body->next = galaxy;

            // Establishing orbital connections
            if (galaxy != NULL) {
                body->parent = galaxy;
                galaxy->child = body;
            }

            galaxy = body;
        }

        token = strtok(NULL, "<");
    }

    free(buf);
}

// Unveiling the cosmic tapestry of the XML constellation
void print_galaxy() {
    celestial_body *body = galaxy;

    while (body != NULL) {
        printf("Celestial Body: %s\n", body->name);
        if (body->parent != NULL) {
            printf("Parent: %s\n", body->parent->name);
        }
        if (body->child != NULL) {
            printf("Child: %s\n", body->child->name);
        }
        printf("\n");

        body = body->next;
    }
}

// Initiating the celestial expedition
int main() {
    // Galactic XML to be parsed
    const char *xml = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
                      "<galaxy>"
                      "<celestial-body name=\"Sol\">"
                      "<celestial-body name=\"Earth\">"
                      "<celestial-body name=\"Moon\"/>"
                      "</celestial-body>"
                      "<celestial-body name=\"Mars\"/>"
                      "<celestial-body name=\"Jupiter\">"
                      "<celestial-body name=\"Ganymede\"/>"
                      "<celestial-body name=\"Europa\"/>"
                      "</celestial-body>"
                      "</galaxy>";

    // Engaging the XML parser to navigate the cosmic realm
    parse_xml(xml);

    // Illuminating the celestial tapestry for interstellar observers
    print_galaxy();

    // Releasing the cosmic resources
    celestial_body *body = galaxy;
    while (body != NULL) {
        celestial_body *next = body->next;
        free(body->name);
        free(body);
        body = next;
    }

    return 0;
}