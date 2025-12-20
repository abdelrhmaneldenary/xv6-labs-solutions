Trace task
///user level///
1- we added trace.c in the make file // so the user can use it like ls ,mkdir
2-in the user/trace.c file we called trac func wich is a syscall so we nee to add the declaration in user.h 
so it can use it so the user can use it in the user program
3-but there is somtheing when we call a syscall from user space we go to teh usys.pl file that generate the assembly code
that we need wich contains ecall that transfer us to the kernel space so add entry('trace') here so the pearl file knows about it
4-but there is still an issue in the code of pearl we need Sys_trace number that tells the kernel to go where using the ecall
so add Systrace 22 in the syscall.h file 

///kernel level
5-now wwe are in syscall.c it is the first thing we are in when we enter the kernel
it tells us to implement sys_trace (but we added exxtern so when it tells us to implemnt sys_trace the kernel dont panic)
6- we now are in sysproc.c that has the kernel implemntation of trace but it has myproc() function wich takes us to proc.c file
7-in proc.c file we change the struct of  struct proc from the file of proc.h and add trace_mask there  so this process id has a trace_mask value saved to it
8- when we return to syscall.c to complete the implemntation of the file we enter syycall fuunction wich determine if we print debug info or not
9-in the case of trace syscall itself it doesnot print anything it just finihs its call but with teh pid trace-> value = the number 
10- but when the exec in the user/trace.c calls exec to the rest of the arguments they will enter the kernel with the same pid 
and therefore they when enter syscall fuunc in syscall.c they will print their info



1- $U/_trace\    Make file
2-int trace(int);   user/user.h
3-entry("trace");   kernel/usys.pl
4-#define SYS_trace  22  kernel/syscall.h
5-[SYS_trace]   sys_trace,extern uint64 sys_trace(void);   kernel/syscall.c
6-uint64 sys_trace(void){}      kernel/sysproc.c
7-int trace_mask;             kernel/proc.h
8-edit fork                 kernel/proc.c
9-void syscall()           kernel/syscall.c




# Sysinfo Task

### ///User Level///

1.  **Define the Interface:** We started in `user/user.h`. We added `struct sysinfo { ... };` and the function declaration `int sysinfo(struct sysinfo*);`. This allows user programs (like the test script) to know what the data looks like and how to call the function.
2.  **Generate Assembly:** When a user calls `sysinfo`, the program needs to jump to the kernel. We went to `user/usys.pl` and added `entry("sysinfo")`. This generates the assembly code with the `ecall` instruction that triggers the switch from User Mode to Kernel Mode.
3.  **Assign the ID:** The assembly code needs a specific number to tell the kernel *which* function to run. We added `#define SYS_sysinfo 23` in `kernel/syscall.h` so both the User and Kernel agree that "23" means "give me system info."

### ///Kernel Level///

4.  **Register the Handler:** We landed in `kernel/syscall.c`, the kernel's entry point. We added `[SYS_sysinfo] sys_sysinfo` to the function pointer array (and the `extern` declaration). Now, when the kernel hears "23", it knows to execute the `sys_sysinfo` function.
5.  **Implement Memory Counting:** We went to `kernel/kalloc.c`, where physical memory is managed. We implemented `count_free_mem()`, which locks the memory list, counts the free pages, and returns the total free bytes.
6.  **Implement Process Counting:** We went to `kernel/proc.c`, where processes live. We implemented `count_process()`, which loops through the process table and counts every slot that is not `UNUSED`.
7.  **Share the Tools:** We updated `kernel/defs.h` with the prototypes for `count_free_mem` and `count_process`. This allows other files (like `sysproc.c`) to "see" and use these new helper functions.
8.  **The System Call Logic:** Finally, we implemented `sys_sysinfo(void)` in `kernel/sysproc.c`. This function calls the two helpers to fill a struct with data. Since the kernel cannot write directly to user variables, it uses `copyout()` to safely transport the struct to the user's memory address.

### File Checklist

1.  `struct sysinfo;` & `int sysinfo();` -> **user/user.h**
2.  `entry("sysinfo");` -> **user/usys.pl**
3.  `#define SYS_sysinfo 23` -> **kernel/syscall.h**
4.  `[SYS_sysinfo] sys_sysinfo,` -> **kernel/syscall.c**
5.  `uint64 count_free_mem(void)` -> **kernel/kalloc.c**
6.  `uint64 count_process(void)` -> **kernel/proc.c**
7.  Add function definitions -> **kernel/defs.h**
8.  `sys_sysinfo` (with `copyout`) -> **kernel/sysproc.c**
