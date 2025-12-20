#include "user/user.h"

int main(int argc,char*argv[]){
    if(argc==1){
        int fd1[2];//the first pipe parent->child 
        int fd2[2];// the second pipe child->parent
        pipe(fd1);
        pipe(fd2);
        int p=fork();

        //parent
        if(p>0){
            close(fd1[0]);//close the reading end of the first pipe
            write(fd1[1],"ping",strlen("ping")+1);//send ping from the parent 
            wait(0);// wait for the child to send
            close(fd2[1]);//close the second pipe of writing
            char child_string[100];
            read(fd2[0],child_string,100);
            int parent_pid=getpid();
            printf("%d: received %s\n",parent_pid,child_string);
            close(fd2[0]);
        }
        //child
        else if (p==0){
            close(fd1[1]);//close the writing end of the first pipe
            char parent_string[100];
            read(fd1[0],parent_string,100);//read from the first pipe
            close(fd1[0]);
            write(fd2[1],"pong",strlen("pong")+1);//send ping from the parent 
            close(fd2[1]);//close the second pipe of writing            
            int child_pid=getpid();
            printf("%d: received %s\n",child_pid,parent_string);
            close(fd2[0]);

        }
        else{
            printf("fork failed");
            exit(0);
        }
        exit(0);
    }
    else{
        printf("the command doesnot have argumnets");
        exit(0);
    }
}