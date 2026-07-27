#include <stdio.h>


// Find Even / Odd Numbers Program
int main()
{
    int firstVal = 0;

    printf("\nEnter Value : ");
    scanf("%d", &firstVal);

    if (firstVal % 2 == 0)
    {
        printf("\nIt is an Even Number");
    }
    else
    {
        printf("\nIt is an Odd Number");
    }

    return 0;
}
