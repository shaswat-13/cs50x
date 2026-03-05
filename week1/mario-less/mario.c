// a program to display staircase of mario

#include <cs50.h>
#include <stdio.h>

int get_height();
void print_stairs(int n);

int main(void)

{
    // asks the user for the height of blocks
    int n = get_height();

    // print the staircase of the given height
    print_stairs(n);
}

// printing the stairs
void print_stairs(int n)
{
    // creating a loop for rows
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            // checking to display either the dots or the hashes
            if (i + j < n - 1)
            {
                printf(" ");
            }
            else
            {
                printf("#");
            }
        }

        // ending the row and shifting to the next row by breaking the line
        printf("\n");
    }
}

// gets positive integer for height
int get_height(void)
{
    int height;
    do
    {
        height = get_int("Height: ");
    }
    while (height < 1);

    return height;
}
