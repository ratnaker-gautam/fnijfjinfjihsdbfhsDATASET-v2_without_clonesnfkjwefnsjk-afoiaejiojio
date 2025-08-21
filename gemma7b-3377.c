//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: introspective
int main()
{
  char text[] = "HELLO WORLD!";
  int i = 0;
  while (text[i] != '\0')
  {
    switch (text[i])
    {
      case 'a':
        Morse_code('.-');
        break;
      case 'b':
        Morse_code('-');
        break;
      case 'c':
        Morse_code('.');
        break;
      case 'd':
        Morse_code('-..');
        break;
      case 'e':
        Morse_code('.');
        break;
      case 'f':
        Morse_code('..-');
        break;
      case 'g':
        Morse_code('--');
        break;
      case 'h':
        Morse_code('....');
        break;
      case 'i':
        Morse_code('-.-');
        break;
      case 'j':
        Morse_code('.---');
        break;
      case 'k':
        Morse_code('-..');
        break;
      case 'l':
        Morse_code('.-..');
        break;
      case 'm':
        Morse_code('--');
        break;
      case 'n':
        Morse_code('-');
        break;
      case 'o':
        Morse_code('---');
        break;
      case 'p':
        Morse_code('.---');
        break;
      case 'q':
        Morse_code('--.-');
        break;
      case 'r':
        Morse_code('.-');
        break;
      case 's':
        Morse_code('...');
        break;
      case 't':
        Morse_code('-');
        break;
      case 'u':
        Morse_code('..-');
        break;
      case 'v':
        Morse_code('...-');
        break;
      case 'w':
        Morse_code('.---');
        break;
      case 'x':
        Morse_code('..-.--');
        break;
      case 'y':
        Morse_code('---.');
        break;
      case 'z':
        Morse_code('.--.');
        break;
    }
    i++;
  }
  return 0;
}

void Morse_code(char symbol)
{
  switch (symbol)
  {
    case '.':
      printf(".-");
      break;
    case '-':
      printf("-");
      break;
    case '/':
      printf(".");
      break;
  }
  printf(" ");
}