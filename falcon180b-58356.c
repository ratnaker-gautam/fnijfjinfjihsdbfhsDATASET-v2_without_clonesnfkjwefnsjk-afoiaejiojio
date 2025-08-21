//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QOS_CLASSES 10

typedef struct {
    char name[32];
    int priority;
} QoSClass;

int main() {
    QoSClass qosClasses[MAX_QOS_CLASSES];
    int numQosClasses = 0;
    char input[1024];

    while (fgets(input, sizeof(input), stdin)) {
        char *token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "QoS") == 0) {
            if (numQosClasses >= MAX_QOS_CLASSES) {
                printf("Error: Too many QoS classes defined.\n");
                exit(1);
            }

            QoSClass *qosClass = &qosClasses[numQosClasses];
            strcpy(qosClass->name, "");
            qosClass->priority = 0;

            char *nameToken = strtok(NULL, " ");
            if (nameToken == NULL) {
                printf("Error: QoS class name not specified.\n");
                exit(1);
            }
            strcpy(qosClass->name, nameToken);

            char *priorityToken = strtok(NULL, " ");
            if (priorityToken == NULL) {
                printf("Error: QoS class priority not specified.\n");
                exit(1);
            }
            qosClass->priority = atoi(priorityToken);

            numQosClasses++;
        }
    }

    printf("QoS classes:\n");
    for (int i = 0; i < numQosClasses; i++) {
        printf("%s (%d)\n", qosClasses[i].name, qosClasses[i].priority);
    }

    return 0;
}