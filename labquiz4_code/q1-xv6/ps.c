#include "types.h"
#include "stat.h"
#include "user.h"

int main(int argc, char *argv[])
{

    int e_flag = 0;
    int pid = getpid(); 
    if (argc > 1 && strcmp(argv[1], "-e") == 0) {
        e_flag = 1;
    }   
    if (!e_flag)
    {
        printf(1, "PID\tNAME\tSTATE\tSYS\tINT\n");
        char* buf = malloc(16);
        buf = "ps";
        int fill_status1 = fill_proc_name(pid, buf);
        if(fill_status1<0){
            printf(1,"error giving name\n");
        }
        char name[16];
        if (get_proc_name(pid, name, sizeof(name)) < 0){
            printf(1,"error\n");
        }
        char state[16];
        if (get_proc_state(pid, state, sizeof(state)) < 0)
            printf(1, "error\n");
        int num_syscalls1 = get_num_syscall(pid);
        int num_interrupt=get_num_timer_interrupts(pid);
        printf(1,"%d\t%s\t%s\t%d\t%d\n",pid,name,state,num_syscalls1,num_interrupt);
    }
    else 
    {
        printf(1, "PID\tSTATE\tSYS\tINT\n"); 
        int pid=0;
        for(pid=1;pid<=64;pid++){
            if(is_proc_valid(pid)){    
                char* buf = malloc(16);
                buf = "ps";
                int fill_status1 = fill_proc_name(pid, buf);
                if(fill_status1<0){
                    printf(1,"error giving name\n");
                }
                
                char state[16];
                if (get_proc_state(pid, state, sizeof(state)) < 0)
                    printf(1, "error\n");
                int num_syscalls1 = get_num_syscall(pid);
                int num_interrupt=get_num_timer_interrupts(pid);
                printf(1,"%d\t%s\t%d\t%d\n",pid,state,num_syscalls1,num_interrupt);
            }
        }
    }
    exit();
}