#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"
#include "syscall.h"

int trace_state = 0;
//Global variable to toggle on/off state for trace, 0 = TRACE_OFF, 1  = TRACE_ON

//and the correspongding function below

extern int syscall_count[];

int 
sys_toggle(void)
{
  // trace_state = !trace_state;

  if(!trace_state){
    // resetting count on OFF to ON 
    memset(syscall_count,0,NSYSCALLS * sizeof(int));
    trace_state = 1;
  }
  else{
    trace_state = 0;
  }

  return 0;
}

//function for sys call to add()
int
sys_add(void)
{
	int a,b;
	argint(0,&a);
	argint(1,&b);
	return a+b;
}

int
sys_fork(void)
{
  return fork();
}

int
sys_exit(void)
{
  exit();
  return 0;  // not reached
}

int
sys_wait(void)
{
  return wait();
}

int
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

int
sys_getpid(void)
{
  return myproc()->pid;
}

int
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

int
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

// return how many clock tick interrupts have occurred
// since start.
int
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}



static char *syscall_names[NSYSCALLS] = {
[SYS_fork]    "sys_fork",
[SYS_exit]    "sys_exit",
[SYS_wait]    "sys_wait",
[SYS_pipe]    "sys_pipe",
[SYS_read]    "sys_read",
[SYS_kill]    "sys_kill",
[SYS_exec]    "sys_exec",
[SYS_fstat]   "sys_fstat",
[SYS_chdir]   "sys_chdir",
[SYS_dup]     "sys_dup",
[SYS_getpid]  "sys_getpid",
[SYS_sbrk]    "sys_sbrk",
[SYS_sleep]   "sys_sleep",
[SYS_uptime]  "sys_uptime",
[SYS_open]    "sys_open",
[SYS_write]   "sys_write",
[SYS_mknod]   "sys_mknod",
[SYS_unlink]  "sys_unlink",
[SYS_link]    "sys_link",
[SYS_mkdir]   "sys_mkdir",
[SYS_close]   "sys_close",
[SYS_toggle]  "sys_toggle",
[SYS_add]     "sys_add",
[SYS_ps]      "sys_ps",
[SYS_print_count] "sys_print_count",
[SYS_send]    "sys_send",
[SYS_recv]    "sys_recv",
[SYS_exec_time] "sys_exec_time",
[SYS_deadline]  "sys_deadline",
[SYS_sched_policy]  "sys_sched_policy",
[SYS_rate]    "sys_rate",
[SYS_send_multi]  "sys_send_multi",
};

int
sys_print_count(void)
{
  int order[NSYSCALLS], cnt[NSYSCALLS];
  int n = 0, i, j, m, t;

  // snapshot counts, keep only syscalls that were called
  for(i = 1; i < NSYSCALLS; i++){
    cnt[i] = syscall_count[i];
    if(cnt[i] > 0 && syscall_names[i])
      order[n++] = i;
  }


  // i add bubble sort 
  for(i = 0; i < n ; i++){
    m=0;
    for(j = 1; j< n; j++){
      if(strncmp(syscall_names[order[j-1]],syscall_names[order[j]], 32 ) > 0 ){
        t = order[j-1];
        order[j-1] = order[j];
        order[j] = t;
        m=1;
      }
    }
    if(!m)
      break; 
  }

  for(i = 0; i < n; i++)
    cprintf("%s %d\n", syscall_names[order[i]], cnt[order[i]]);
  return 0;
}