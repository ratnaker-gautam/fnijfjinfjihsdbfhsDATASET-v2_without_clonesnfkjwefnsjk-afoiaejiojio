//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 10

typedef struct DreamNode {
    char *dream;
    struct DreamNode *next;
} DreamNode;

DreamNode* createDreamNode(const char *dream) {
    DreamNode *newNode = (DreamNode*)malloc(sizeof(DreamNode));
    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed for DreamNode\n");
        exit(EXIT_FAILURE);
    }

    newNode->dream = (char*)malloc(strlen(dream) + 1);
    if (newNode->dream == NULL) {
        fprintf(stderr, "Memory allocation failed for dream string\n");
        exit(EXIT_FAILURE);
    }
    strcpy(newNode->dream, dream);
    newNode->next = NULL;
    
    return newNode;
}

void freeDreamList(DreamNode *head) {
    DreamNode *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp->dream);
        free(temp);
    }
}

void whisperIntoTheVoid(char *message) {
    printf("Whispering to the void: %s\n", message);
}

void danceWithTheShadows(DreamNode *head) {
    DreamNode *temp = head;
    int steps = 0;

    while (temp != NULL) {
        printf("Dancing with the shadow of: %s\n", temp->dream);
        steps++;
        temp = temp->next;
    }

    printf("Total dance steps: %d\n", steps);
}

DreamNode* summonDreams(int count) {
    DreamNode *head = NULL;
    DreamNode *last = NULL;
    
    char *dreams[MAX_SIZE] = {
        "Flying through a candy-coated sky",
        "Swimming in a sea of stars",
        "Conversing with sentient trees",
        "Falling into a bottomless cup of tea",
        "Riding rainbows made of whispers",
        "Eating shadows sprinkled with moonlight",
        "Waltzing with time in a pocket watch",
        "Hugging the breeze on a stolen cloud",
        "Planting kisses on the sun",
        "Building castles in the sound of silence"
    };

    for (int i = 0; i < count; i++) {
        DreamNode *newNode = createDreamNode(dreams[i]);
        if (head == NULL) {
            head = newNode;
            last = newNode;
        } else {
            last->next = newNode;
            last = newNode;
        }
    }

    return head;
}

void tellTheTale(DreamNode *dreams) {
    if (dreams == NULL) {
        printf("No dreams to tell, only echoes of silence.\n");
        return;
    }
    
    printf("Once upon a dream...\n");
    danceWithTheShadows(dreams);
    printf("And they all lived in surrealistic harmony.\n");
}

int main() {
    srand(time(NULL));
    
    int dreamCount = rand() % MAX_SIZE + 1; // Random count between 1 and 10
    printf("Creating %d dreams...\n", dreamCount);
    
    DreamNode *dreams = summonDreams(dreamCount);
    
    tellTheTale(dreams);
    
    whisperIntoTheVoid("Let these dreams wander forever...");
    
    freeDreamList(dreams);
    
    return 0;
}