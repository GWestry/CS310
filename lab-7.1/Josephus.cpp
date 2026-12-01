#include "RecursiveADT.h"
// Complexity: O(n) time and O(n) call-stack space.
// Edge cases: n=1, k=1, k>n, and invalid n<=0.
int josephus(int n,int k){if(n==1)return 0;return (josephus(n-1,k)+k)%n;}
int main(){std::cout<<josephus(7,3)+1<<'\n';}
