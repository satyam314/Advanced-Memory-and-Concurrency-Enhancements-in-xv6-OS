#include "types.h"
#include "stat.h"
#include "user.h"
#include "fcntl.h"

int main(void)
{
  int assign_addr1 = 20 * 4 * 1024;
  int assign_addr2 = 21 * 4 * 1024;
  printf(1, "No page assigned yet!\n");
  printf(1, "numvp: %d numpp: %d\n", numvp(), numpp());
  if (assign_page(assign_addr1) < 0){
    printf(1, "Assigning page1 unsuccesful\n");
    exit();
  }
  printf(1, "Virtual Page1 assigned!\n");
  printf(1, "numvp: %d numpp: %d\n", numvp(), numpp());
  if (assign_page(assign_addr2) < 0)
  {
    printf(1, "Assigning page2 unsuccesful\n");
    exit();
  }
  printf(1, "Virtual Page2 assigned!\n");
  printf(1, "numvp: %d numpp: %d\n", numvp(), numpp());
  char *addr1 = (char *)assign_addr1;
  addr1[0] = 'a';
  printf(1, "Write on Virtual Page1\n");
  printf(1, "numvp: %d numpp: %d\n", numvp(), numpp());
  int child = fork();

  if (child == 0){
    printf(1, "--------------- From Child: -----------------\n");
    // char *addr = (char *) assign_addr;
    printf(1, "Value at assign_addr1 is %c\n", addr1[0]);
    char *addr2 = (char *)assign_addr2;
    addr2[0] = 'a';
    printf(1, "Write on Virtual Page2\n");
    printf(1, "numvp: %d numpp: %d\n", numvp(), numpp());
  }
  else{
    wait();
    printf(1, "-------------- From Parent: -----------------\n");
    printf(1, "numvp: %d numpp: %d\n", numvp(), numpp());
   }

  exit();
 
}