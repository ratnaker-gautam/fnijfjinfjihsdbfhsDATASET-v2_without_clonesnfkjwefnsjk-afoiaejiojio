//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

typedef struct {
 int a;
 char b;
 uint32_t c;
} MyStruct;

void func(int a, char b, uint32_t c) {
 int d = a & ~b;
 uint32_t e = c | 0x12345678;
 char f = ~b & 0x7f;

 printf("d: %d\n", d);
 printf("e: %x\n", e);
 printf("f: %c\n", f);
}

int main() {
 MyStruct x = { 5, 'A', 0x12345678 };
 func(x.a, x.b, x.c);

 int fd = open("test.txt", O_RDWR);
 if (fd < 0) {
 perror("open");
 exit(1);
 }

 char buf[1024];
 ssize_t bytes_read = read(fd, buf, sizeof(buf));
 if (bytes_read < 0) {
 perror("read");
 close(fd);
 exit(1);
 }

 close(fd);

 printf("Bytes read: %ld\n", bytes_read);

 uint32_t g = 0x12345678;
 g &= 0x0000F800;
 g |= 0x00000780;

 printf("g: %x\n", g);

 int h = 10;
 h <<= 3;
 printf("h: %d\n", h);

 return 0;
}