#include <stdio.h>
#define Maxsize 100
int main()
{
    int i, n, floor[Maxsize] = {0};
    double time = 0;
    printf("Please input:\n");
    scanf("%d", &n);
    for (i = 0; i < n; i++)
    {
        scanf("%d", &floor[i]);
    }
    time += floor[0] * 5.9;
    for (i = 1; i < n; i++)
    {
        if (floor[i] > floor[i - 1])
        {
            time += (floor[i] - floor[i - 1]) * 5.9;
        }
        else if (floor[i] < floor[i - 1])
        {
            time += (floor[i - 1] - floor[i]) * 5.9;
        }
    }
    printf("%lf", time);
}