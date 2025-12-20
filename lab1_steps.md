1-before any task there was an error while compliling using make qemu 
the problem is the 2021 compiler let the recursion error but the new compiler dont so you need 
to change in the makefile the flags and add this -Wno-infinite-recursion CFLAGS = -Wall -Werror -O -fno-omit-frame-pointer -ggdb -Wno-infinite-recursion
(line 94)


SLEEP task
0-there is a stupid error where you need to include kernel/types.h at the user.h file because it use uint and xv6 doesnt conatain it by standard 
1- make the sleep.c in the folder of user 
2- u need to include user.h because it contain the defintion of the kernel functions we want to call
3-add the file name to the make file uprogs


PINGPONG task
1-added the file pingpong in user folder
2-added the file in uprogs in the make file


PRIMES task
1-added the primes in user
2-added it in the uprogs in the makefile

FIND task
1-added find in user
2-added it in the uprogs in the makefile

XARGS task 
1-added xargs in user
2-added it in the uprogs in the makefile
