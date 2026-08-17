#include "types.h"
#include "user.h"

/*

Check whether multiple messages can be sent between processes

*/

int main(){
    initPubSub();
    int r = fork();
    if(r == 0){
        
        registerSub();
        printf(1, "subscribed to topic\n");
        int msg[10];
        int len = retrieve(msg, 10);
        sleep(100);
        if(len == -1){
            printf(1, "retrieve failed\n");
        }
        else{
            printf(1, "retrieved: ");
            for(int i = 0; i < 10; i++){
                printf(1, "%d ", msg[i]);
            }
            printf(1, "\n");
        }
        exit();
    }
    else{
        sleep(100);
        registerPub();
        int msg[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
        publish(msg, 10);
        printf(1, "published: ");
        for (int i = 0; i < 10; i++){
            printf(1, "%d ", msg[i]);
        }
        printf(1, "\n");
        wait();
        exit();
    }
}