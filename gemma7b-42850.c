//Gemma-7B DATASET v1.0 Category: Alien Language Translator ; Style: artistic
#include <stdio.h>
#include <string.h>

#define ALIEN_SOUND "zap zap zap!"

void translate_alien(char *alien_phrase)
{
  char translated_phrase[256];
  int i = 0;
  translated_phrase[0] = '\0';

  while (alien_phrase[i] != '\0')
  {
    switch (alien_phrase[i])
    {
      case 'z':
        translated_phrase[i] = 'A';
        break;
      case 'Z':
        translated_phrase[i] = 'A';
        break;
      case 'x':
        translated_phrase[i] = 'B';
        break;
      case 'X':
        translated_phrase[i] = 'B';
        break;
      case 'c':
        translated_phrase[i] = 'C';
        break;
      case 'C':
        translated_phrase[i] = 'C';
        break;
      case 'r':
        translated_phrase[i] = 'D';
        break;
      case 'R':
        translated_phrase[i] = 'D';
        break;
      default:
        translated_phrase[i] = alien_phrase[i];
    }

    i++;
  }

  translated_phrase[i] = '\0';

  printf("%s\n", translated_phrase);
  printf(ALIEN_SOUND "\n");
}

int main()
{
  char alien_phrase[256] = "extraterrestrial greetings, my friend!";

  translate_alien(alien_phrase);

  return 0;
}