#include "types.h"      
#include "user.h"

void forkprint(){
    printf(1, "Forked into function (PID: %d)\n", getpid());
    welcomeDone(); 
}

int main(int argc, char *argv[]) 
{ 
    printf(1, "Hey, I am trying xv6\n"); 
    hello();
    helloYou("H");
    int pid1 = fork();
    if(pid1 == 0) {
	pstree();
	sleep(30);
        exit();
    }
    int pid2 = fork();
    if(pid2 == 0) {
	sleep(10);
	getSiblings();
        exit();
    }
    else if(pid1 != 0 && pid2!=0){
        getChildren();
	pstree();
    }
    int is_p_valid = is_proc_valid(4);
    printf(1, "%d\n", is_p_valid);
    char buf[16];
    if(get_proc_state(pid1, buf, sizeof(buf))){
  	printf(1, "PID %d is %s\n", pid1, buf);
        if(fill_proc_name(pid1, "Hello") == 0){
	    printf(1, "fill_proc_name failed\n");
	}
	else{
	    char buf2[16];
	    if(get_proc_name(pid1, buf2, sizeof(buf2))){
	         printf(1, "PID %d's name: %s\n",pid1, buf2);
	    }
	    else{
		 printf(1, "get_proc_name failed\n");
	    }
	    int num_syscalls = get_num_syscall(pid1);
	    printf(1, "PID %d's number of syscalls: %d\n", pid1, num_syscalls);
            int num_timer_interrupts = get_num_timer_interrupts(getpid());
            printf(1, "PID %d's number of timer interrupts: %d\n", getpid(), num_timer_interrupts);
	}
    }
    else
    	printf(1, "PID %d not found\n", pid1);
    printf(1, "Priority order (PID: %d): %d\n", getpid(), getprio());
    wait();
    printf(1, "-----Part C-----\n");
    int prPID = fork();
    printf(1, "%d\n", prPID);
    if(prPID == 0){
	setprio(2);
        printf(1, "Priority order (PID: %d): %d\n", getpid(), getprio());
	int prPID2 = fork();
	printf(1, "	%d\n", prPID2);
	if(prPID2 == 0){
	    setprio(20);
    	    printf(1, "Priority order (PID: %d): %d\n", getpid(), getprio());
	    for(int i = 1; i < 1000000; i++)for(int j = 1; j < 1000000; j++)for(int k = 1; k < 1000000; k++);
	    printf(1, "Exiting %d\n", getpid());
	    exit();
	}
	else{
	    setprio(1);
	    printf(1, "Priority order (PID: %d): %d\n", getpid(), getprio());
	    for(int i = 1; i < 1000000; i++)for(int j = 1; j < 1000000; j++)for(int k = 1; k < 1000000; k++);
	    printf(1, "Exiting %d\n", getpid());
	    exit();
	}
    }
    wait();
    welcomeFunction(&forkprint);
    int pid3 = fork();
    if(pid3 == 0){
    	printf(1, "This is PID %d, reaching the end\n", getpid());
	exit();
    }
    printf(1, "This is PID %d, reaching the end\n", getpid());
    wait();
    char *buff = malloc(4096);
    if(!buff){
        printf(1, "malloc failed\n");
    }
    buff[0] = 42;
    int va = (int)buff;
    int pa = getva2pa(va);
    if(pa < 0){
	printf(1, "getva2pa failed \n");
    }
    else{
	printf(1, "va %p -> pa 0x%x\n", va, pa);
    }
    free(buff);
    exit();
}
