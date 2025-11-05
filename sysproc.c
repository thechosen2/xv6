#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"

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

int
sys_hello(void)
{
  cprintf("Hello\n");
  return 0;
}

int
sys_helloYou(void){
  char *name;
  if(argstr(0, &name) < 0){
    cprintf("Failed\n");
    return -1;
  }
  cprintf("Hello, %s!\n", name);
  return 0;
}

int
sys_getChildren(void)
{
  getChildren();
  return 0;
}

int
sys_getSiblings(void)
{
  getSiblings();
  return 0;
}

int
sys_pstree(void)
{
  struct proc *p = myproc();
  pstree(p, 0);
  return 0;
}

int
sys_is_proc_valid(int)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return is_proc_valid(pid);
}

int
sys_get_proc_state(void)
{
  int pid;
  char *buf;
  int size;

  if(argint(0, &pid) < 0 || argptr(1, &buf, 0) < 0 || argint(2, &size) < 0)
    return -1;

  return get_proc_state(pid, buf, size);
}

int
sys_fill_proc_name(void)
{
  int pid;
  char *name;
  
  if(argint(0, &pid) < 0 || argptr(1, &name, 0) < 0)
    return -1;

  return fill_proc_name(pid, name);
}

int
sys_get_proc_name(void)
{
  int pid;
  char *buf;
  int size;
  
  if(argint(0, &pid) < 0 || argptr(1, &buf, 0) < 0 || argint(2, &size) < 0)
    return -1;

  return get_proc_name(pid, buf, size);
}

int
sys_get_num_syscall(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;

  return get_num_syscall(pid);
}

int
sys_get_num_timer_interrupts(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;

  return get_num_timer_interrupts(pid);
}

int
sys_setprio(void)
{
  int n;
  if(argint(0, &n) < 0)
    return -1;

  setprio(n);
  return 0;
}

int
sys_getprio(void)
{
  return getprio();
}

int
sys_welcomeFunction(void)
{
  char* fptr;
  if(argptr(0, &fptr, 1) < 0)
    return -1;
  myproc()->welcome_func = (uint)fptr;
  return 0;
}

int
sys_welcomeDone(void)
{
  struct proc *p = myproc();
  if(p->return_eip == 0)
    return -1;
  p->tf->eip = p->return_eip;
  p->tf->esp = p->return_esp;
  p->return_eip = 0;
  p->return_esp = 0;
  return 0;
}

int
sys_getva2pa(void)
{
  int va;
  if(argint(0, &va) < 0)
    return -1;
  return getva2pa(va);
}

int
sys_trace(void)
{
  trace();
  return 0;
}
