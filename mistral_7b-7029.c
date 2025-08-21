//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>

typedef struct _genome { char dna[100000]; int len; } genome;

void dna_rand(genome* g) {
 int i;
 for(i = 0; i < g->len; i++) g->dna[i] = rand() % 4 + 'A';
}

void dna_write(char* fname, genome g) {
 int fd = open(fname, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
 write(fd, g.dna, g.len);
 close(fd);
}

genome dna_read(char* fname) {
 genome g;
 int fd = open(fname, O_RDONLY);
 read(fd, g.dna, 100000);
 g.len = lseek(fd, 0, SEEK_END) - 1;
 close(fd);
 return g;
}

void dna_seq(genome a, genome b) {
 int i, j, k, l, m;
 char* seq1 = malloc(a.len + 1), *seq2 = malloc(b.len + 1);
 char* result = malloc(a.len + b.len + 1);
 for(i = j = 0; i < a.len && j < b.len; i++, j++) {
 if(a.dna[i] == b.dna[j]) {
 seq1[i] = a.dna[i];
 seq2[j] = b.dna[j];
 }
 }
 for(l = i = 0; i < a.len; i++) {
 if(seq1[i] == seq2[i]) {
 result[l++] = seq1[i];
 } else {
 seq1[i] = seq2[i] = result[l++] = 'N';
 }
 }
 for(k = m = 0; k < l; k++) {
 if(result[k] != 'N') {
 printf("%c", result[k]);
 } else {
 usleep(10000);
 printf("?");
 }
 }
 free(seq1);
 free(seq2);
 free(result);
}

int main(int argc, char* argv[]) {
 genome a, b;
 srand(time(NULL));
 dna_rand(&a);
 dna_write("genome1.txt", a);
 dna_rand(&b);
 dna_write("genome2.txt", b);
 sleep(1);
 a = dna_read("genome1.txt");
 b = dna_read("genome2.txt");
 dna_seq(a, b);
 return 0;
}