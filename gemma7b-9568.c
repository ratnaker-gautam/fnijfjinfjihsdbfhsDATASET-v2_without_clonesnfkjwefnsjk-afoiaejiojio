//Gemma-7B DATASET v1.0 Category: Antivirus scanner ; Style: curious
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Virus {
  char name[20];
  char signature[100];
  struct Virus* next;
} Virus;

void scanForViruses(char* file) {
  FILE* filePtr = fopen(file, "r");
  if (filePtr == NULL) {
    return;
  }

  Virus* virusList = NULL;
  char line[1024];

  while (fgets(line, 1024, filePtr) != NULL) {
    char* virusName = strstr(line, "Virus Name:");
    char* virusSignature = strstr(line, "Virus Signature:");

    if (virusName && virusSignature) {
      virusName = virusName + 12;
      virusSignature = virusSignature + 16;

      Virus* newVirus = (Virus*)malloc(sizeof(Virus));
      strcpy(newVirus->name, virusName);
      strcpy(newVirus->signature, virusSignature);
      newVirus->next = virusList;
      virusList = newVirus;
    }
  }

  fclose(filePtr);

  // Print the virus list
  Virus* currentVirus = virusList;
  while (currentVirus) {
    printf("Virus Name: %s\n", currentVirus->name);
    printf("Virus Signature: %s\n", currentVirus->signature);
    printf("\n");
    currentVirus = currentVirus->next;
  }
}

int main() {
  scanForViruses("virus.txt");

  return 0;
}