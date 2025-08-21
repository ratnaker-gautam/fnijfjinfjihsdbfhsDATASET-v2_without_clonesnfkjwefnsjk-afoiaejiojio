//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: accurate
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct TextBlock {
  char *text;
  int length;
} TextBlock;

int main() {
  char text[] = "This is a long text that I want to summarize. It is a very long text, but I will summarize it for you.";
  int textLength = strlen(text);

  TextBlock *textBlocks = malloc(sizeof(TextBlock) * 2);
  textBlocks[0].text = malloc(textLength + 1);
  textBlocks[0].length = textLength;
  memcpy(textBlocks[0].text, text, textLength);

  textBlocks[1].text = malloc(MAX_BUFFER_SIZE);
  textBlocks[1].length = 0;

  summarizeText(textBlocks, 0.2);

  printf("Summarized text:\n");
  printf("%s", textBlocks[1].text);

  free(textBlocks[0].text);
  free(textBlocks[0].text);
  free(textBlocks);

  return 0;
}

void summarizeText(TextBlock *textBlocks, double summaryRatio) {
  int targetLength = (int)(textBlocks[0].length * summaryRatio);
  int i, j, k = 0;
  char *summary = textBlocks[1].text;

  for (i = 0; i < textBlocks[0].length; i++) {
    for (j = 0; j < textBlocks[0].length; j++) {
      if (i != j && textBlocks[0].text[i] == textBlocks[0].text[j] && textBlocks[0].text[i] != '\0') {
        k++;
      }
    }

    if (k > targetLength) {
      break;
    }

    summary[k] = textBlocks[0].text[i];
    k++;
  }

  textBlocks[1].length = k;
}