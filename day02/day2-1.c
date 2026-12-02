#include <stdio.h>
#include <stdlib.h>


int main (int argc, char *argv[])
{
  if (argc != 2) {
    fprintf(stderr, "USAGE: ./day2 foo.txt\n");
    return -1;
  }

  FILE *f = fopen(argv[1], "r");
  long sum = 0;
  int curr = 0;
  int diff;
  char c;

  while (fscanf(f, "%c", &c) != EOF) {
      switch (c) {
          case 'r':
              diff = 6 - curr;
              curr = 0;
              break;
          case 'o':
              diff = 1 - curr;
              if (diff <= 0) diff += 6;
              curr = 1;
              break;
          case 'y':
              diff = 2 - curr;
              if (diff <= 0) diff += 6;
              curr = 2;
              break;
          case 'g':
              diff = 3 - curr;
              if (diff <= 0) diff += 6;
              curr = 3;
              break;
          case 'b':
              diff = 4 - curr;
              if (diff <= 0) diff += 6;
              curr = 4;
              break;
          case 'v':
              diff = 5 - curr;
              if (diff <= 0) diff += 6;
              curr = 5;
              break;
          default:
              diff = 0;
      }
      sum += diff;
  }

  printf("%ld\n", sum);
}
