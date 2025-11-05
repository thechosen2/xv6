#include "types.h"
#include "user.h"

int main(int argc, char *argv[]){
     char name[16];
     char state[16];
     int num_syscalls = 0;
     int num_timer_interrupts = 0;
     if(argc == 2 && argv[1][0] == '-' && argv[1][1] == 'e'){
         printf(1, "PID \t STATE \t \t SYS \t INT\n");
     	 for(int pid = 0; pid <64; pid++){
		if(is_proc_valid(pid) == 1){	
			get_proc_state(pid, state, sizeof(state)); 
			num_syscalls = get_num_syscall(pid); 
			num_timer_interrupts = get_num_timer_interrupts(pid); 
			printf(1, "%d \t %s \t %d \t %d \n", pid, state, num_syscalls, num_timer_interrupts);
	        } 
	 }
     }
     else if(argc == 1){
     	     printf(1, "PID \t NAME \t STATE \t \t SYS \t INT\n");
	     int pid = getpid();
	     get_proc_name(pid, name, sizeof(name));
	     get_proc_state(pid, state, sizeof(state));
	     num_syscalls = get_num_syscall(pid);
	     num_timer_interrupts = get_num_timer_interrupts(pid);
	     printf(1, "%d \t %s \t %s \t %d \t %d \n", pid, name, state, num_syscalls, num_timer_interrupts);
     }
     exit();
}
