//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_LENGTH 256
#define MAX_VALUE_LENGTH 1024
#define MAX_XML_SIZE 8192

typedef struct XMLNode {
    char tag[MAX_TAG_LENGTH];
    char value[MAX_VALUE_LENGTH];
    struct XMLNode *next;
} XMLNode;

XMLNode* create_node(const char *tag, const char *value) {
    XMLNode *node = (XMLNode *)malloc(sizeof(XMLNode));
    if (node) {
        strncpy(node->tag, tag, MAX_TAG_LENGTH);
        strncpy(node->value, value, MAX_VALUE_LENGTH);
        node->next = NULL;
    }
    return node;
}

void append_node(XMLNode **head, const char *tag, const char *value) {
    XMLNode *new_node = create_node(tag, value);
    if (!new_node) return;

    if (*head == NULL) {
        *head = new_node;
    } else {
        XMLNode *current = *head;
        while (current->next) {
            current = current->next;
        }
        current->next = new_node;
    }
}

void free_list(XMLNode *head) {
    XMLNode *current = head;
    while (current) {
        XMLNode *temp = current;
        current = current->next;
        free(temp);
    }
}

void print_xml_nodes(XMLNode *head) {
    XMLNode *current = head;
    while(current) {
        printf("Tag: %s, Value: %s\n", current->tag, current->value);
        current = current->next;
    }
}

void parse_xml(const char *xml_data, XMLNode **head) {
    char tag[MAX_TAG_LENGTH];
    char value[MAX_VALUE_LENGTH];
    int i = 0, j = 0, recording_value = 0;

    while (xml_data[i] != '\0') {
        if (xml_data[i] == '<') {
            // Found a tag
            j = 0; // resetting tag index
            i++;
            while (xml_data[i] != '>' && xml_data[i] != ' ' && xml_data[i] != '\0') {
                tag[j++] = xml_data[i++];
            }
            tag[j] = '\0';

            // Check for self-closing tag
            if (xml_data[i] == '/') {
                // Skip this self-closing tag processing
                i++;
                while(xml_data[i] != '>') i++;
                i++; // Move past '>'
                continue;
            }

            // Prepare to record value if exists
            recording_value = 1;
            j = 0; // reset value buffer
            while(xml_data[i] != '<' && xml_data[i] != '\0') {
                if (recording_value && xml_data[i] != '/') {
                    value[j++] = xml_data[i++];
                } else {
                    i++;
                }
            }
            value[j] = '\0';
            append_node(head, tag, value);
            i--; // Move back to process next '<'
        }
        i++; // next char
    }
}

int main() {
    char input_xml[MAX_XML_SIZE] = 
        "<cybernetics><robot type='assassin'>T800</robot><neural_net>Layer 12</neural_net></cybernetics>";
    
    XMLNode *head = NULL;
    
    printf("Initiating XML Parsing in Cybernetic Realms...\n\n");
    parse_xml(input_xml, &head);
    print_xml_nodes(head);

    free_list(head);
    
    printf("\nMemory Cleared. XML Parsing Complete.\n");
    return 0;
}