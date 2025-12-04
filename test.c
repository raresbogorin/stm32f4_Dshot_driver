#include <stdio.h>

int main(void)
{
	int n = 123456;
	int temp = n;
    int div = 1;
    while(temp>0)
    {
        temp /= 10;
        //len++;
        div *= 10;
    }
    div /= 10;

    while(div>0)
    {
        //int digit = n/div;
        //char ch = '0'+(char)(n/div);
        printf("%c\n", ('0'+(char)(n/div)));
        n = n-((n/div)*div);
        div /= 10;
    }
    printf("\n");
    while(1);
    
    return 0;
}