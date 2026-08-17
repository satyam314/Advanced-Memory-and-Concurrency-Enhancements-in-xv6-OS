#include "types.h"
#include "defs.h"
#include "param.h"
#include "mmu.h"
#include "proc.h"
#include "fs.h"
#include "spinlock.h"
#include "sleeplock.h"
#include "file.h"

struct psm{
    int numElements; // tracks the last location where a message was written
    int topicPageSize; // size of each topic page
    // Besides these, you may need the following:
    // 1] A channel for the topic, so readers can sleep on it
    // 2] A lock for the topic, so that readers and writers can synchronize access to the topic
    // 3] A page for the topic, so that readers and writers can read/write to it
};
  
void initpsm(struct psm* psmInstance) {
  psmInstance->numElements = 0;
  psmInstance->topicPageSize = 1024;
  // Allocate memory for the topic page, 1 page should be sufficient
  // Also remember to initialize the lock and channel appropriately, if you are using pointers, remember to allocate memory for them as well
}  

int psmRetrieve(struct psm* psmInstance, int* buff, int length) {
  return -1;
}

int psmPublish(struct psm* psmInstance, int* buff, int length) {
  return -1;
}

