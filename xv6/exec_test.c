#include "types.h"
#include "user.h"

int
main(int argc, char *argv[])
{
  int start = uptime();
  int pid = fork();

  if(pid < 0){
    printf(1, "fork failed\n");
    exit();
  }

  if(pid == 0){
    for(;;)
      ;                      
    // child: spin until the kernel terminates it
  }

  // parent: configure the child. Order matters, 
  // schedulability check needs exec_time and deadline already set.
  if(exec_time(pid, 50) < 0 ||
     deadline(pid, 100) < 0 ||
     sched_policy(pid, 0) < 0){
    printf(1, "setup failed / not schedulable\n");
    kill(pid);               // otherwise wait() would hang on an endless child
    wait();
    exit();
  }

  wait();
  printf(1, "elapsed ticks: %d\n", uptime() - start);
  exit();
}