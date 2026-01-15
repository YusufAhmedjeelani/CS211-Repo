# include <stdio.h>

int main(){
    
   int x = 5;
   int y = 7;
   int z = 3;
   int* p = &x;
   int* q = &y;
   int* r = p;
    
    *p = *r + *q;

    printf("%d\n", x);

   




}