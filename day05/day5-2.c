#include <stdio.h>
#include <stdlib.h>

struct queue {
    int n;
    struct queue *next;
};

int main (int argc, char *argv[])
{
  if (argc != 2) {
    fprintf(stderr, "USAGE: ./day5 foo.txt\n");
    return -1;
  }

  FILE *f = fopen(argv[1], "r");
  char c;
  int n_buttons = 0;
  int *visited = malloc(10000 * sizeof(int));

  while ((c = fgetc(f)) != EOF)
      if (c == '[')
          ++n_buttons;

  struct queue *head = malloc(sizeof(struct queue));
  head->n = 0;
  head->next = NULL;
  struct queue *tail = head;
  visited[0] = 1;

  while (head != NULL) {
      int prev = head->n, curr, num;
      rewind(f);
      for (int i = 0; i < n_buttons; ++i) {
          while ((c = fgetc(f)) != '['); // get to next button
          switch (c = fgetc(f)) {
              case '*':
                  fscanf(f, "%d", &curr);
                  num = prev * curr;
                  if (num < 10000 && !visited[num]) {
                      struct queue *q = malloc(sizeof(struct queue));
                      q->n = num;
                      q->next = NULL;
                      tail->next = q;
                      tail = q;
                      visited[num] = 1;
                  }
                  break;
              case '/':
                  fscanf(f, "%d", &curr);
                  num = prev / curr;
                  if (num < 10000 && !visited[num]) {
                      struct queue *q = malloc(sizeof(struct queue));
                      q->n = num;
                      q->next = NULL;
                      tail->next = q;
                      tail = q;
                      visited[num] = 1;
                  }
                  break;
              case 'o':;
                  char buffer[8]; // 4 digit decimal has at most 5 octal digits
                  snprintf(buffer, sizeof(buffer), "%o", prev);
                  int oct = atoi(buffer);
                  if (oct < 10000 && !visited[oct]) {
                      struct queue *q = malloc(sizeof(struct queue));
                      q->n = oct;
                      q->next = NULL;
                      tail->next = q;
                      tail = q;
                      visited[oct] = 1;
                  }
                  break;
              case 'b':
                  num = prev / 10;
                  if (num < 10000 && !visited[num]) {
                      struct queue *q = malloc(sizeof(struct queue));
                      q->n = num;
                      q->next = NULL;
                      tail->next = q;
                      tail = q;
                      visited[num] = 1;
                  }
                  break;
              default:
                  ungetc(c, f);
                  fscanf(f, "%d", &curr);
                  if ((c = fgetc(f)) == ']') {
                      num = prev * 10 + curr;
                      if (num < 10000 && !visited[num]) {
                          struct queue *q = malloc(sizeof(struct queue));
                          q->n = num;
                          q->next = NULL;
                          tail->next = q;
                          tail = q;
                          visited[num] = 1;
                      }
                  } else {
                      int swap, result = 0, multiplier = 1, prev_copy = prev;
                      fscanf(f, ">%d", &swap);
                      if (prev_copy == 0 && curr == 0 && swap < 10000 && !visited[swap]) {
                          struct queue *q = malloc(sizeof(struct queue));
                          q->n = swap;
                          q->next = NULL;
                          tail->next = q;
                          tail = q;
                          visited[swap] = 1;
                          break;
                      }
                      while (prev_copy > 0) {
                          int digit = prev_copy % 10;
                          if (digit == curr)
                              digit = swap;
                          result += multiplier * digit;
                          prev_copy /= 10;
                          multiplier *= 10;
                      }
                      if (result < 10000 && !visited[result]) {
                          struct queue *q = malloc(sizeof(struct queue));
                          q->n = result;
                          q->next = NULL;
                          tail->next = q;
                          tail = q;
                          visited[result] = 1;
                      }
                  }
          }
      }
      struct queue *tmp = head;
      head = head->next;
      free(tmp);
  }

  unsigned long sum = 0;
  for (int i = 1; i < 10000; ++i)
      if (visited[i])
          sum += i;

  printf("%lu\n", sum);
}
