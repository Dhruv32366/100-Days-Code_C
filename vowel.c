#include <stdio.h>
int main(void) {
 
    char diagraph;
    printf("Enter your alphabet: ");
    scanf("%c", &diagraph);
    
    if (diagraph == 'a' || diagraph == 'e' || diagraph == 'i' || diagraph == 'o' || diagraph == 'u')
    {printf("It is an vowel");}

    else
    {printf("It is not an vowel");}
    

    return 0;
}