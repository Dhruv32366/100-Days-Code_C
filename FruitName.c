#include <stdio.h>



// Fruit Character Name Program
int main()
{
    char fruitChar[100];

    printf("Enter Fruit Character Name: ");
    scanf("%99s", fruitChar);

    if (fruitChar[0] == 'a' || fruitChar[0] == 'A')
    {
        printf("\nApple");
    }
    else if (fruitChar[0] == 'b' || fruitChar[0] == 'B')
    {
        printf("\nBanana");
    }
    else if (fruitChar[0] == 'c' || fruitChar[0] == 'C')
    {
        printf("\nCherry");
    }
    else
    {
        printf("\nInvalid Fruit Name");
    }

}
