#include "user/user.h"

int 
main(int argc ,char *argv[]){
    if(argc==2){
        int sleep_time =atoi(argv[1]);
        sleep(sleep_time);
    }
    else{
        printf("the number of argument is wrong , ex. sleep time");
    }
    exit (0);
}