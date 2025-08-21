//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: Alan Turing
void main() {
  char text[] = "Hello World!";
  char morse[] = ".... . .-.. .-.. --- .-- --- .-. .-.. -..";
  char output[100];

  for (int i = 0; i < strlen(text); i++) {
    if (text[i] == 'a') {
      output[i] = morse[0];
    } else if (text[i] == 'b') {
      output[i] = morse[1];
    } else if (text[i] == 'c') {
      output[i] = morse[2];
    } else if (text[i] == 'd') {
      output[i] = morse[3];
    } else if (text[i] == 'e') {
      output[i] = morse[4];
    } else if (text[i] == 'f') {
      output[i] = morse[5];
    } else if (text[i] == 'g') {
      output[i] = morse[6];
    } else if (text[i] == 'h') {
      output[i] = morse[7];
    } else if (text[i] == 'i') {
      output[i] = morse[8];
    } else if (text[i] == 'j') {
      output[i] = morse[9];
    } else if (text[i] == 'k') {
      output[i] = morse[10];
    } else if (text[i] == 'l') {
      output[i] = morse[11];
    } else if (text[i] == 'm') {
      output[i] = morse[12];
    } else if (text[i] == 'n') {
      output[i] = morse[13];
    } else if (text[i] == 'o') {
      output[i] = morse[14];
    } else if (text[i] == 'p') {
      output[i] = morse[15];
    } else if (text[i] == 'q') {
      output[i] = morse[16];
    } else if (text[i] == 'r') {
      output[i] = morse[17];
    } else if (text[i] == 's') {
      output[i] = morse[18];
    } else if (text[i] == 't') {
      output[i] = morse[19];
    } else if (text[i] == 'u') {
      output[i] = morse[20];
    } else if (text[i] == 'v') {
      output[i] = morse[21];
    } else if (text[i] == 'w') {
      output[i] = morse[22];
    } else if (text[i] == 'x') {
      output[i] = morse[23];
    } else if (text[i] == 'y') {
      output[i] = morse[24];
    } else if (text[i] == 'z') {
      output[i] = morse[25];
    } else {
      output[i] = text[i];
    }
  }

  printf("%s", output);
}