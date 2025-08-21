//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_RESOURCES 100
#define MAX_ACTION_TYPES 5

typedef enum {
    RESOURCE_HYDRATION,
    RESOURCE_NUTRIENTS,
    RESOURCE_TEMPERATURE,
    RESOURCE_LIGHT,
    RESOURCE_HARVEST
} ResourceType;

typedef struct {
    ResourceType type;
    int value;
} Resource;

typedef struct {
    Resource resources[MAX_RESOURCES];
    int resourceCount;
} Colony;

void initializeColony(Colony* colony) {
    colony->resourceCount = 0;
}

int addResource(Colony* colony, ResourceType type, int value) {
    if (colony->resourceCount >= MAX_RESOURCES) {
        fprintf(stderr, "Error: Maximum resources reached!\n");
        return -1; // Resource addition failed
    }
    
    colony->resources[colony->resourceCount].type = type;
    colony->resources[colony->resourceCount].value = value;
    colony->resourceCount++;
    return 0; // Resource added successfully
}

void displayResources(const Colony* colony) {
    printf("Current Resources:\n");
    for (int i = 0; i < colony->resourceCount; i++) {
        printf(" - Resource Type: %d, Value: %d\n", colony->resources[i].type, colony->resources[i].value);
    }
    printf("--End of resources--\n");
}

void handleResourceError(int errorCode) {
    switch (errorCode) {
        case -1:
            fprintf(stderr, "Resource limit exceeded.\n");
            break;
        case -2:
            fprintf(stderr, "Invalid resource type.\n");
            break;
        default:
            fprintf(stderr, "Unknown error occurred.\n");
    }
}

void performActions(Colony* colony) {
    for (int i = 0; i < colony->resourceCount; i++) {
        Resource* res = &colony->resources[i];
        switch (res->type) {
            case RESOURCE_HYDRATION:
                if (res->value < 20) {
                    printf("Action: Activating hydration system...\n");
                }
                break;
            case RESOURCE_NUTRIENTS:
                if (res->value < 30) {
                    printf("Action: Delivering nutrient supply...\n");
                }
                break;
            case RESOURCE_TEMPERATURE:
                if (res->value > 35) {
                    printf("Action: Cooling system engaged...\n");
                }
                break;
            case RESOURCE_LIGHT:
                printf("Action: Adjusting light levels to optimize growth...\n");
                break;
            case RESOURCE_HARVEST:
                printf("Action: Initiating harvest sequence...\n");
                break;
            default:
                handleResourceError(-2);
                break;
        }
    }
}

int main() {
    Colony colony;
    initializeColony(&colony);
    
    // Simulate random resource generation
    srand(time(NULL));
    
    for (int i = 0; i < 10; i++) {
        ResourceType type = rand() % MAX_ACTION_TYPES;
        int value = rand() % 50;
        
        if (addResource(&colony, type, value) != 0) {
            handleResourceError(-1);
        }
    }
    
    displayResources(&colony);
    performActions(&colony);
    
    return 0;
}