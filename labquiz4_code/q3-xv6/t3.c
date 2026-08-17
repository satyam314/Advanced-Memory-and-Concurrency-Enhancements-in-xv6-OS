#include "types.h"
#include "user.h"

/*

Check whether multiple readers can read the same message

*/

int main(){
    initPubSub();
    int r = fork();
    if (r == 0) {
        
        registerSub();
        int buff[10];
        retrieve(buff,10);
        sleep(100);
        printf(1,"[Child1] retrieved: ");
        for (int i=0; i < 10; i++) {
            printf(1,"%d ",buff[i]);
        }
        printf(1,"\n");

    }
    else {
        r = fork();
        if (r == 0) {

            registerSub();
            int buff[5];
            retrieve(buff,5);
            sleep(100);
            printf(1,"[Child2] retrieved: ");
            for (int i=0; i < 5; i++) {
                printf(1,"%d ",buff[i]);
            }
            printf(1,"\n");

        }
        else {
            r = fork(); 
            if (r == 0) {

                registerSub();
                int buff[15];
                retrieve(buff,15);
                sleep(100);
                printf(1,"[Child3] retrieved: ");
                for (int i=0; i < 15; i++) {
                    printf(1,"%d ",buff[i]);
                }
                printf(1,"\n");

            }
            else {

                sleep(100);
                int msg[3] = {1,2,3};
                registerPub();
                publish(msg,3);
                printf(1,"[Parent] published: ");
                for (int i = 0; i < 3; i++){
                    printf(1, "%d ", msg[i]);
                }
                printf(1, "\n");
                int msg2[3] = {4,5,6};
                publish(msg2,3);
                printf(1,"[Parent] published: ");
                for (int i = 0; i < 3; i++){
                    printf(1, "%d ", msg2[i]);
                }
                printf(1, "\n");
                wait();
                int msg3[4] = {7,8,9,10};
                publish(msg3,4);
                printf(1,"[Parent] published: ");
                for (int i = 0; i < 4; i++){
                    printf(1, "%d ", msg3[i]);
                }
                printf(1, "\n");
                wait();
                publish(msg,3);
                printf(1,"[Parent] published: ");
                for (int i = 0; i < 3; i++){
                    printf(1, "%d ", msg[i]);
                }
                printf(1, "\n");
                publish(msg2,2);
                printf(1,"[Parent] published: ");
                for (int i = 0; i < 2; i++){
                    printf(1, "%d ", msg2[i]);
                }
                printf(1, "\n");
                wait();

            }
        }
    }
    exit();
}