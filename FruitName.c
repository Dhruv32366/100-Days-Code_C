#include <stdio.h>

int main(void)
{
    char alphabet ;
    printf("Enter your alphabet: ");
    scanf("%c", &alphabet);
    //printf("position 0 :%c",alphabet);
    
    if (alphabet == 'a' || alphabet == 'A')
    {
        printf("Apple");
    }
    else if (alphabet == 'b' || alphabet == 'B')
    {
        printf("Banana");
    }
    else if (alphabet == 'c' || alphabet == 'C')
    {
        printf("Cherry");
    }
    else if (alphabet == 'd' || alphabet == 'D')
    {
        printf("Dates");
    } 
    else if (alphabet == 'e' || alphabet == 'E')
    {
        printf("Elderberry");
    }
    else
    {
        printf("Invalid Statement");
    }
    return 0;
}