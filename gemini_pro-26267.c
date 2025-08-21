//GEMINI-pro DATASET v1.0 Category: Educational ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of characters in a word
#define MAX_WORD_LENGTH 20

// Define the maximum number of words in a sentence
#define MAX_SENTENCE_LENGTH 100

// Define the maximum number of sentences in a paragraph
#define MAX_PARAGRAPH_LENGTH 10

// Define the maximum number of paragraphs in a text
#define MAX_TEXT_LENGTH 10

// Define the structure of a word
typedef struct {
  char word[MAX_WORD_LENGTH];
  int length;
} Word;

// Define the structure of a sentence
typedef struct {
  Word words[MAX_SENTENCE_LENGTH];
  int length;
} Sentence;

// Define the structure of a paragraph
typedef struct {
  Sentence sentences[MAX_PARAGRAPH_LENGTH];
  int length;
} Paragraph;

// Define the structure of a text
typedef struct {
  Paragraph paragraphs[MAX_TEXT_LENGTH];
  int length;
} Text;

// Create a new word
Word* new_word(char* word) {
  Word* new_word = malloc(sizeof(Word));
  strcpy(new_word->word, word);
  new_word->length = strlen(word);
  return new_word;
}

// Create a new sentence
Sentence* new_sentence(char* sentence) {
  Sentence* new_sentence = malloc(sizeof(Sentence));
  char* word = strtok(sentence, " ");
  int i = 0;
  while (word != NULL) {
    new_sentence->words[i] = *new_word(word);
    i++;
    word = strtok(NULL, " ");
  }
  new_sentence->length = i;
  return new_sentence;
}

// Create a new paragraph
Paragraph* new_paragraph(char* paragraph) {
  Paragraph* new_paragraph = malloc(sizeof(Paragraph));
  char* sentence = strtok(paragraph, ".");
  int i = 0;
  while (sentence != NULL) {
    new_paragraph->sentences[i] = *new_sentence(sentence);
    i++;
    sentence = strtok(NULL, ".");
  }
  new_paragraph->length = i;
  return new_paragraph;
}

// Create a new text
Text* new_text(char* text) {
  Text* new_text = malloc(sizeof(Text));
  char* paragraph = strtok(text, "\n");
  int i = 0;
  while (paragraph != NULL) {
    new_text->paragraphs[i] = *new_paragraph(paragraph);
    i++;
    paragraph = strtok(NULL, "\n");
  }
  new_text->length = i;
  return new_text;
}

// Print a word
void print_word(Word* word) {
  printf("%s ", word->word);
}

// Print a sentence
void print_sentence(Sentence* sentence) {
  for (int i = 0; i < sentence->length; i++) {
    print_word(&sentence->words[i]);
  }
  printf("\n");
}

// Print a paragraph
void print_paragraph(Paragraph* paragraph) {
  for (int i = 0; i < paragraph->length; i++) {
    print_sentence(&paragraph->sentences[i]);
  }
  printf("\n");
}

// Print a text
void print_text(Text* text) {
  for (int i = 0; i < text->length; i++) {
    print_paragraph(&text->paragraphs[i]);
  }
}

// Main function
int main() {
  // Create a new text
  Text* text = new_text("This is a sample text.\nThis is another sample text.\nThis is the last sample text.");

  // Print the text
  print_text(text);

  return 0;
}