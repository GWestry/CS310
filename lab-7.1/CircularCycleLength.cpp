#include "RecursiveADT.h"
// Complexity: O(n) time and O(n) call-stack space.
// Edge cases: empty and one-node circular list.
int cycleLength(CNode* h,CNode* p,int count=0){if(!p)return 0;if(count&&p==h)return count;return cycleLength(h,p->next,count+1);}
int main(){CNode*h=makeCircularList({1,2,3,4});std::cout<<cycleLength(h,h)<<'\n';deleteCircularList(h);}
