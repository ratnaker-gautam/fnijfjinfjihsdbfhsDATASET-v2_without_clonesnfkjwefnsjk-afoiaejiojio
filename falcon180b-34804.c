//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODE_NAME_LEN 100
#define MAX_NODE_VALUE_LEN 200

typedef struct {
    char name[MAX_NODE_NAME_LEN];
    char value[MAX_NODE_VALUE_LEN];
} node_t;

typedef struct {
    int num_nodes;
    node_t nodes[100];
} xml_t;

xml_t* create_xml() {
    xml_t* xml = (xml_t*)malloc(sizeof(xml_t));
    if (xml == NULL) {
        printf("Error: could not allocate memory for XML\n");
        return NULL;
    }
    xml->num_nodes = 0;
    return xml;
}

void destroy_xml(xml_t* xml) {
    free(xml);
}

int add_node(xml_t* xml, const char* name, const char* value) {
    if (xml->num_nodes >= 100) {
        printf("Error: XML can only have 100 nodes\n");
        return -1;
    }
    strncpy(xml->nodes[xml->num_nodes].name, name, MAX_NODE_NAME_LEN);
    strncpy(xml->nodes[xml->num_nodes].value, value, MAX_NODE_VALUE_LEN);
    xml->num_nodes++;
    return 0;
}

int main() {
    xml_t* xml = create_xml();
    if (xml == NULL) {
        return 1;
    }
    add_node(xml, "name", "John Smith");
    add_node(xml, "age", "30");
    add_node(xml, "city", "New York");
    printf("XML:\n");
    for (int i = 0; i < xml->num_nodes; i++) {
        printf("Node %d: name=%s, value=%s\n", i, xml->nodes[i].name, xml->nodes[i].value);
    }
    destroy_xml(xml);
    return 0;
}