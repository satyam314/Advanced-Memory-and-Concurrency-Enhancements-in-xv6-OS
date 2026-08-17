#include "types.h"
#include "stat.h"
#include "user.h"
#include "fcntl.h"

int main(void)
{
    printf(1, "No page assigned yet!\n");
    printf(1, "numvp: %d, numpp: %d\n", numvp(), numpp());
    int assign_addr = 20 * 4 * 1024;
    // int wrong_assign_addr = 22 * 4 * 1024;
    if (assign_page(assign_addr) < 0)
    {
        printf(1, "Assign page failed\n");
        exit();
    };
    printf(1, "Virtual Page assignment\n");
    printf(1, "numvp: %d, numpp: %d\n", numvp(), numpp());

    char *addr = (char *)assign_addr;
    addr[0] = 'a';
    printf(1, "Write on Virtual Page\n");
    printf(1, "numvp: %d, numpp: %d\n", numvp(), numpp());
    exit();
}