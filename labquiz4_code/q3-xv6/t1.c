#include "types.h"
#include "user.h"
/*

Just check basic message passing between processes

*/
int main(){
    initPubSub();
    int r = fork();
    if (r == 0){
        
        registerSub();
        int buff;
        int len = retrieve(&buff, 1);
        sleep(100);
        if (len == -1){
            printf(1, "retrieve failed\n");
        }
        else{
            printf(1, "retrieved message: %d\n",buff);
        }
        exit();
    }
    else{
        sleep(100);
        registerPub();
        int msg = 5;
        publish(&msg, 1);
        printf(1, "published message: %d\n",msg);
        wait();
        exit();
    }
    return 0;
}