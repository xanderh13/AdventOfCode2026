#include <stdio.h>
#include <stdlib.h>


int main (int argc, char *argv[])
{
  if (argc != 2) {
    fprintf(stderr, "USAGE: ./day4 foo.txt\n");
    return -1;
  }

  FILE *f = fopen(argv[1], "r");
  unsigned long sum = 0;
  unsigned len = 0;
  char c;
  long pos = ftell(f);

  while (fscanf(f, "%c", &c) != EOF) {
      if (c != '\n')
          ++len;
      else {
          fseek(f, pos, SEEK_SET);
          char *barcode = malloc(len * sizeof(char));
          for (int i = 0; i < len; ++i)
              barcode[i] = fgetc(f);
          fgetc(f);
          pos = ftell(f);

          for (int i = 1; i <= len; ++i) { // i = potential num instructions
              if (i == len) {
                  sum += i;
                  break;
              }
              int valid = 1;
              for (int j = 0; j < i; ++j) { // j = position
                  char curr = '?';
                  for (int k = j; k < len; k += i) {
                      if (barcode[k] == '?')
                          continue;
                      if (curr == '?')
                          curr = barcode[k];
                      else if (curr != barcode[k]) {
                          valid = 0;
                          break;
                      }
                  }
                  if (!valid)
                      break;
              }
              if (valid) {
                  sum += i;
                  break;
              }
          }
          len = 0;
      }
  }

  printf("%lu\n", sum);
}
