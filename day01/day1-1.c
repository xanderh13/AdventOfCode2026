#include <stdio.h>
#include <stdlib.h>


int main (int argc, char *argv[])
{
  if (argc != 2) {
    fprintf(stderr, "USAGE: ./day1 foo.txt\n");
    return -1;
  }

  FILE *f = fopen(argv[1], "r");
  int *arr = (int *) malloc(sizeof(int) * 1000);
  int num;

  while (fscanf(f, "%d\n", &num) != EOF)
      ++arr[num];

  int first = 0, second = 0, third = 0;
  for (int i = 0; i < 1000; ++i) {
      if (arr[i] > arr[first]) {
          third = second;
          second = first;
          first = i;
      } else if (arr[i] > arr[second]) {
          third = second;
          second = i;
      } else if (arr[i] > arr[third])
          third = i;
  }
  unsigned long prod = first*second*third;
  printf("%lu\n", prod);
}
