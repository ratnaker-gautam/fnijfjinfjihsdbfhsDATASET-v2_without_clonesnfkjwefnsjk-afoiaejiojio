//Gemma-7B DATASET v1.0 Category: Building a XML Parser ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char data[MAX_BUFFER_SIZE];
    struct Node* next;
} Node;

typedef struct Parser {
    Node* head;
    char current_element[MAX_BUFFER_SIZE];
    char current_attribute[MAX_BUFFER_SIZE];
    int state;
} Parser;

enum State {
    START,
    IN_ELEMENT,
    IN_ATTRIBUTE,
    AFTER_CLOSE
};

void parse_xml(char* xml_data) {
    Parser parser;
    parser.head = NULL;
    parser.current_element[0] = '\0';
    parser.current_attribute[0] = '\0';
    parser.state = START;

    for (int i = 0; xml_data[i] != '\0'; i++) {
        switch (parser.state) {
            case START:
                if (xml_data[i] == '<') {
                    parser.state = IN_ELEMENT;
                    parser.current_element[0] = xml_data[i + 1];
                    parser.current_element[1] = '\0';
                }
                break;
            case IN_ELEMENT:
                if (xml_data[i] == '>') {
                    parser.state = AFTER_CLOSE;
                    Node* node = (Node*)malloc(sizeof(Node));
                    node->next = parser.head;
                    parser.head = node;
                    node->data[0] = '\0';
                } else if (xml_data[i] == '"') {
                    parser.state = IN_ATTRIBUTE;
                    parser.current_attribute[0] = xml_data[i + 1];
                    parser.current_attribute[1] = '\0';
                } else {
                    strcat(parser.current_element, xml_data[i]);
                }
                break;
            case IN_ATTRIBUTE:
                if (xml_data[i] == '"') {
                    parser.state = IN_ELEMENT;
                    strcat(parser.head->data, parser.current_attribute);
                    strcat(parser.head->data, "\n");
                } else {
                    strcat(parser.current_attribute, xml_data[i]);
                }
                break;
            case AFTER_CLOSE:
                if (xml_data[i] == '>') {
                    parser.state = START;
                }
                break;
        }
    }

    parser.head = NULL;
}

int main() {
    char* xml_data = "<foo bar=\"baz\">Hello, world!</foo>";
    parse_xml(xml_data);

    return 0;
}