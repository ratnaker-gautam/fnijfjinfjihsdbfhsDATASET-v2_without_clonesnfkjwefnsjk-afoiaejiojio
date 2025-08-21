//Gemma-7B DATASET v1.0 Category: Alien Language Translator ; Style: interoperable
#include <stdio.h>
#include <string.h>

#define MAX_TRANSLATE 1024

char alien_symbols[] = {
  '⚏', '⚏', '⚏', '⚏', '⚏',
  '⚏', '⚏', '⚏', '⚏', '⚏',
  '⚏', '⚏', '⚏', '⚏', '⚏',
  '⚏', '⚏', '⚏', '⚏', '⚏',
  '⚏', '⚏', '⚏', '⚏', '⚏',
  '⚏', '⚏', '⚏', '⚏', '⚏'
};

char alien_sounds[] = {
  '꭭', '꭭', '꭭', '꭭', '꭭',
  '꭭', '꭭', '꭭', '꭭', '꭭',
  '꭭', '꭭', '꭭', '꭭', '꭭',
  '꭭', '꭭', '꭭', '꭭', '꭭',
  '꭭', '꭭', '꭭', '꭭', '꭭',
  '꭭', '꭭', '꭭', '꭭', '꭭'
};

void translate_alien(char *alien_text)
{
  int i, j, length = strlen(alien_text);
  char translated_text[MAX_TRANSLATE] = "";

  for (i = 0; i < length; i++)
  {
    for (j = 0; j < 20; j++)
    {
      if (alien_text[i] == alien_symbols[j])
      {
        translated_text[i] = alien_sounds[j];
      }
    }
  }

  printf("%s", translated_text);
}

int main()
{
  char alien_text[] = "⚏꭭⚏⚏꭭⚏⚏꭭";

  translate_alien(alien_text);

  return 0;
}