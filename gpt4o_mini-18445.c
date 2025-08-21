//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARACTERS 1024
#define MAX_TAGS 100
#define MAX_ELEMENTS 100

// Define XML tag structure
typedef struct {
    char name[MAX_CHARACTERS];
    char content[MAX_CHARACTERS];
} XmlTag;

// Initialize our XML parser silly style
void wake_up(XmlTag *tag) {
    strcpy(tag->name, "WakeUpTag");
    strcpy(tag->content, "Wake up! It's time to parse some XML!");
}

// Function to parse XML
int parse_xml(const char *xml_data, XmlTag tags[], int *tag_count) {
    char *current, *end;
    current = strstr(xml_data, "<");
    
    while (current) {
        // Find closing tag
        end = strstr(current, ">");
        if (!end) {
            printf("Error: Broken tag! Looks like a cat got to it!\n");
            return -1;
        }

        // Extract tag name
        int tag_name_length = end - current - 1; // -1 to skip '<'
        if (tag_name_length > 0 && *tag_count < MAX_TAGS) {
            strncpy(tags[*tag_count].name, current + 1, tag_name_length);
            tags[*tag_count].name[tag_name_length] = '\0'; // Null-terminate
            sprintf(tags[*tag_count].content, "Content of %s: How about some jokes instead?", tags[*tag_count].name);
            (*tag_count)++;
        }

        // Move to next tag
        current = strstr(end + 1, "<");
    }
    return 0;
}

// Function to print parsed XML tags
void print_parsed_tags(XmlTag tags[], int tag_count) {
    printf("\nLets check the parsed tags, shall we?\n");
    for (int i = 0; i < tag_count; i++) {
        printf("Tag Name: [%s]\n", tags[i].name);
        printf("Content: [%s]\n", tags[i].content);
    }
}

int main(int argc, char *argv[]) {
    // Welcome message
    printf("Welcome to the Silly XML Parser 3000!\n");
    printf("Get ready to laugh and learn as we parse some serious stuff!\n");

    // Sample XML data
    const char *xml_data =
        "<greeting>Hey there!</greeting>"
        "<farewell>See ya later, alligator!</farewell>"
        "<laughter>Ha! Ha! Haha!</laughter>";

    XmlTag tags[MAX_TAGS];
    int tag_count = 0;

    // Wake up our parser!
    XmlTag wake_up_tag;
    wake_up(&wake_up_tag);
    printf("%s\n", wake_up_tag.content);

    // Parsing the XML (hold your horses, it's happening!)
    if (parse_xml(xml_data, tags, &tag_count) != 0) {
        printf("Oops! Something went wrong. Just like my love life!\n");
        return EXIT_FAILURE;
    }

    // All done, let's present the results!
    print_parsed_tags(tags, tag_count);

    // Concluding silliness
    printf("\nThank you for joining our wild XML adventure!\n");
    printf("Until next time... keep parsing and laughing!\n");

    return EXIT_SUCCESS;
}