#include <stdio.h>
#define MAX 10

struct Point
{
    int x;
    int y;
};

void Banner()
{
    printf("                               ======================================================================================================================================================\n");
    printf("                               ======================================================================================================================================================\n");
    printf("                               ########  #######  ##     ## ########  #### ########       ###    ########   #######   ######     ###    ##       ##    ## ########   ######  ######## \n");
    printf("                                    ##  ##     ## ###   ### ##     ##  ##  ##            ## ##   ##     ## ##     ## ##    ##   ## ##   ##        ##  ##  ##     ## ##    ## ##      \n");
    printf("                                   ##   ##     ## #### #### ##     ##  ##  ##           ##   ##  ##     ## ##     ## ##        ##   ##  ##         ####   ##     ## ##       ##      \n");
    printf("                                  ##    ##     ## ## ### ## ########   ##  ######      ##     ## ########  ##     ## ##       ##     ## ##          ##    ########   ######  ######   \n");
    printf("                                 ##     ##     ## ##     ## ##     ##  ##  ##          ######### ##        ##     ## ##       ######### ##          ##    ##              ## ##       \n");
    printf("                                ##      ##     ## ##     ## ##     ##  ##  ##          ##     ## ##        ##     ## ##    ## ##     ## ##          ##    ##        ##    ## ##        \n");
    printf("                               ########  #######  ##     ## ########  #### ########    ##     ## ##         #######   ######  ##     ## ########    ##    ##         ######  ########\n");
    printf("                               =====================================================================================================================================================\n");
    printf("                               =====================================================================================================================================================\n");
    printf("                                                                                          H E L L O   P L A Y E R                                                                     \n");
}

void Grid(int n, int grid[MAX][MAX], int step)
{
    printf("\n--- After %d time step(s) ---\n",step);
    for (int i=0;i<n;i++)
    {
        for (int j=0;j<n;j++)
        {
            if (grid[i][j]==-1)
            {
                printf(" X ");
            }
            else
            {
                printf(" %d ",grid[i][j]);
            }
        }
        printf("\n");
    }
}

int main()
{
    Banner();
    printf("Welcome to the city full of zombies!\n\n");
    int n;
    printf("Enter City size N: ");
    scanf("%d", &n);

    if (n<1 || n>MAX)
    {
        printf("Invalid city!!! City size must be between 1 and %d\n", MAX);
        return 0;
    }

    int grid[MAX][MAX];
    printf("Enter grid rows (use 0 for safe, 1 for infected, -1 for blocked):\n");
    int Safe=0;
    for (int i=0;i<n;i++)
    {
        for (int j=0;j<n;j++)
        {
            scanf("%d", &grid[i][j]);
            if (grid[i][j]==0)
            {
                Safe++;
            }
        }
    }

    struct Point q[MAX * MAX];
    int front=0,rear=0;

    for (int i=0;i<n;i++)
    {
        for (int j=0;j<n;j++)
        {
            if (grid[i][j]==1)
            {
                q[rear].x=i;
                q[rear].y=j;
                rear++;
            }
        }
    }

    Grid(n, grid, 0);
    if (Safe==0)
    {
        printf("\nNo safe cells to infect. Time steps = 0\n");
        return 0;
    }

    if (front==rear)
    {
        printf("\nThe city is empty.\n");
        return 0;
    }

    int time=0;

    while (front<rear && Safe>0)
    {
        int levelSize=rear-front;
        int infectedThisRound = 0;

        for (int s=0;s<levelSize;s++)
        {
            struct Point p=q[front];
            front++;

            if (p.x-1>=0)   /*UP*/
            {
                int nx=p.x-1;
                int ny=p.y;
                if (grid[nx][ny]==0)
                {
                    grid[nx][ny]=1;
                    q[rear].x=nx;
                    q[rear].y=ny;
                    rear++;
                    infectedThisRound++;
                    Safe--;
                }
            }

            if (p.x+1<n)   /*DOWN*/
            {
                int nx=p.x+1;
                int ny=p.y;
                if (grid[nx][ny]==0)
                {
                    grid[nx][ny]=1;
                    q[rear].x=nx;
                    q[rear].y=ny;
                    rear++;
                    infectedThisRound++;
                    Safe--;
                }
            }

            if (p.y-1>=0)   /*LEFT*/
            {
                int nx=p.x;
                int ny=p.y-1;
                if (grid[nx][ny]==0)
                {
                    grid[nx][ny]=1;
                    q[rear].x=nx;
                    q[rear].y=ny;
                    rear++;
                    infectedThisRound++;
                    Safe--;
                }
            }

            if (p.y+1<n)    /*RIGHT*/
            {
                int nx=p.x;
                int ny=p.y+1;
                if (grid[nx][ny]==0)
                {
                    grid[nx][ny]=1;
                    q[rear].x=nx;
                    q[rear].y=ny;
                    rear++;
                    infectedThisRound++;
                    Safe--;
                }
            }
        }

        if (infectedThisRound>0)
        {
            time++;
            Grid(n,grid,time);
        }
        else
        {
            break;
        }
    }

    if (Safe==0)
    {
        printf("\nAll reachable safe cells infected in %d time step(s).\n", time);
    }
    else
    {
        printf("\nInfection stopped. Remaining safe cells: %d\n", Safe);
        printf("Time steps performed: %d\n", time);
    }
    return 0;
}
