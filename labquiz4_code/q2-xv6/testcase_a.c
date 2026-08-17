#include "types.h"
#include "stat.h"
#include "user.h"
#include "fcntl.h"

int main(void)
{
  int ret;
  printf(1, "No page assigned yet!\n");
  printf(1, "numvp: %d, numpp: %d\n", numvp(), numpp());
  ret = assign_page(-1234);
  if (ret < 0)
    printf(1, "Assign Page failed for wrong input\n");
  int assign_addr = 20 * 4 * 1024;
  // int wrong_assign_addr = 22 * 4 * 1024;
  if (assign_page(assign_addr) < 0){
    printf(1, "Assign page failed\n");
    exit();
  };
  printf(1, "Virtual Page assigned\n");
  printf(1, "numvp: %d, numpp: %d\n", numvp(), numpp());
  exit();
}