#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


int fE(char s[]){
    char* p = &s[0];//ALWAYS POINTS TO THE ELEMENT
    while( *p != '\0'){
        p++;

    } 
    return p - s;
}


int main(){
    printf ("%d", fE("linked"));


    return 0;
}



