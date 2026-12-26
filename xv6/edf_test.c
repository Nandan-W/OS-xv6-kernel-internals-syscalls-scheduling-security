#include "types.h"
#include "user.h"

int
main(int argc, char *argv[])
{
  int dl[3] = {120, 80, 40};
  int pid[3], i;

  for(i = 0; i < 3; i++){
    pid[i] = fork();
    if(pid[i] == 0){
      sleep(20);          // wait until all three are accepted
      for(;;)
        ;
    }
  }

  for(i = 0; i < 3; i++){
    exec_time(pid[i], 5);
    deadline(pid[i], dl[i]);
    if(sched_policy(pid[i], 0) != 0)
      printf(1, "pid %d refused\n", pid[i]);
    printf(1, "pid %d deadline %d\n", pid[i], dl[i]);
  }
  printf(1, "expected order: %d %d %d\n", pid[2], pid[1], pid[0]);

  for(i = 0; i < 3; i++)
    wait();
  exit();
}
