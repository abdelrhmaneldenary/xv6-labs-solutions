#include "user/user.h"

// int is_prime(int number){
//     for(int i=2;i<=35;i++){
//         if(number%i==0){
//             return 0;
//         }
//     return 1;
//     }
// }


void routine(int *fd1){
    int num;
    int first_prime;
    if(read(fd1[0],&num,sizeof(num))==0){
        exit(0);
    }
    first_prime=num;
    printf("prime %d\n",first_prime);
    int fd2[2];
    pipe(fd2);
    int p=fork();
    if(p>0){
        while(read(fd1[0],&num,sizeof(num))>0){               
                if(num%first_prime==0){
                }
                else{
                    write(fd2[1],&num,sizeof(num));
                }           
        }
        close(fd1[0]);
        close(fd2[1]);
    }
    else{
         close(fd1[0]);
         close(fd2[1]);
        if(first_prime<=35){
            routine(fd2);
        }        
        else{
            close(fd2[0]);
            exit (0);
        }
    }      
    wait(0);
    exit(0);
}

int 
main(int argc,char*argv[]){
    int fd1[2];
    pipe(fd1);
    int p=fork();
    //parent
    if(p>0){
        close(fd1[0]);
        for(int i=2;i<=35;i++){
            write(fd1[1],&i,sizeof(i));
        }
        close(fd1[1]);
        wait(0);// lozom el clean code
        exit(0);
    }
    //child
    else if(p==0){
        close(fd1[1]);// close it so the cchhild that reads the data stops as if there is any process that has this end open the child will wait forever
        routine(fd1);
    }
    //failed
    else{
        printf("forking failed");
        exit(0);
    }       
}