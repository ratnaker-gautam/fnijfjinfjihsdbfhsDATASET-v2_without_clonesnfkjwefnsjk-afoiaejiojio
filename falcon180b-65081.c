//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PORTS 1024
#define MAX_CLASSES 64
#define MAX_RULES 256
#define MAX_CLASS_NAME 32
#define MAX_RULE_NAME 32

typedef struct {
    char name[MAX_CLASS_NAME];
    int priority;
} qos_class_t;

typedef struct {
    char name[MAX_RULE_NAME];
    int class_id;
    int dst_port;
    int src_port;
    int protocol;
    int priority;
} qos_rule_t;

qos_class_t classes[MAX_CLASSES];
qos_rule_t rules[MAX_RULES];

void add_class(char* name, int priority) {
    int i;
    for (i = 0; i < MAX_CLASSES; i++) {
        if (classes[i].name[0] == '\0') {
            strncpy(classes[i].name, name, MAX_CLASS_NAME);
            classes[i].priority = priority;
            return;
        }
    }
    printf("Error: Maximum number of classes reached.\n");
}

void add_rule(char* name, int class_id, int dst_port, int src_port, int protocol, int priority) {
    int i;
    for (i = 0; i < MAX_RULES; i++) {
        if (rules[i].name[0] == '\0') {
            strncpy(rules[i].name, name, MAX_RULE_NAME);
            rules[i].class_id = class_id;
            rules[i].dst_port = dst_port;
            rules[i].src_port = src_port;
            rules[i].protocol = protocol;
            rules[i].priority = priority;
            return;
        }
    }
    printf("Error: Maximum number of rules reached.\n");
}

int main() {
    add_class("High", 1);
    add_class("Medium", 2);
    add_class("Low", 3);

    add_rule("Web", 1, 80, 0, 6, 1);
    add_rule("Mail", 2, 25, 0, 6, 2);
    add_rule("FTP", 3, 21, 0, 6, 3);

    return 0;
}