#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"

uint64
sys_exit(void)
{
  int n;
  if(argint(0, &n) < 0)
    return -1;
  exit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return fork();
}

uint64
sys_wait(void)
{
  uint64 p;
  if(argaddr(0, &p) < 0)
    return -1;
  return wait(p);
}

uint64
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

uint64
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

uint64
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}
// Sets the alarm interval and handler
uint64
sys_sigalarm(void)
{
  int interval;
  uint64 handler;

  if(argint(0, &interval) < 0 || argaddr(1, &handler) < 0)
    return -1;

  struct proc *p = myproc();
  p->interval = interval;
  p->handler = handler;
  p->ticks_count = 0; // Reset counter
  return 0;
}

// Restores the saved state
uint64
sys_sigreturn(void)
{
  struct proc *p = myproc();
  
  // 1. Restore the trapframe from the backup
  // This puts registers (PC, SP, etc.) back to where they were before the alarm.
  if(p->handling_alarm){
     *p->trapframe = *p->alarm_tf; 
     p->handling_alarm = 0; // Allow new alarms now
  }
  
  // Return to the *restored* execution flow (the return value here doesn't matter much
  // because the trapframe overwrite will override the return register a0)
  return p->trapframe->a0;
}