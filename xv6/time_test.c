#include "types.h"
#include "user.h"

#define NP 8

volatile int *arr;     // volatile: the compiler must really read it every round

int
part_sum(int from, int to, int rounds)
{
  int i, r, sum = 0;

  for(r = 0; r < rounds; r++){
    sum = 0;
    for(i = from; i < to; i++)
      sum += arr[i];
  }
  return sum;
}

int
main(int argc, char *argv[])
{
  int parent = getpid();
  int size, rounds, part, i, id, sum, start, t1, t2, m[2];

  if(argc != 3){
    printf(1, "usage: time_test size rounds\n");
    exit();
  }
  size = atoi(argv[1]) / NP * NP;      // make it divide evenly
  rounds = atoi(argv[2]);
  part = size / NP;

  arr = malloc(size * sizeof(int));
  if(arr == 0){
    printf(1, "malloc failed\n");
    exit();
  }
  for(i = 0; i < size; i++)
    arr[i] = i % 10;

  // one process
  start = uptime();
  sum = part_sum(0, size, rounds);
  t1 = uptime() - start;
  printf(1, "1 process:   sum %d, %d ticks\n", sum, t1);

  // NP processes, fork and wait included
  start = uptime();
  id = 0;
  for(i = 1; i < NP; i++){
    if(fork() == 0){
      id = i;
      break;
    }
  }
  sum = part_sum(id * part, (id + 1) * part, rounds);
  if(id != 0){
    m[0] = sum;
    send(getpid(), parent, m);
    exit();
  }
  for(i = 1; i < NP; i++){
    recv(m);
    sum += m[0];
  }
  for(i = 1; i < NP; i++)
    wait();
  t2 = uptime() - start;
  printf(1, "%d processes: sum %d, %d ticks\n", NP, sum, t2);
  exit();
}
