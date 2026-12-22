#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 3
#define SIZE_PLACE 10

bool check(char p[SIZE][SIZE]) {

    // note : this is user to check winnig possibilities

    bool diagonals = (p[1][1] != ' ')  && ((p[0][0] == p[1][1] && p[1][1] == p[2][2]) || (p[0][2] == p[1][1] && p[1][1] == p[2][0]));
    
    for (int i = 0; i < SIZE; i++)
    {
        bool rows = (p[i][1] != ' ')  && (p[i][0] == p[i][1] && p[i][1] == p[i][2]);
        bool columns = (p[0][i] != ' ') && (p[0][i] == p[1][i] && p[1][i] == p[2][i]);

        if (columns || rows || diagonals)
        {
            return true;
        }

    }
    
    return false;

}

void choice_to_array(int choice, int  * r, int * c) {

        // for friendly choice !
        *r = 0;

        while (choice > 3)
        {
            (*r)++;
            choice -= 3;
        }

        *c = choice - 1;
    
}

void print_xo(char p[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
    {   
        printf("| ");
        for (int j = 0; j < SIZE; j++)
        {
            printf("%c | ", p[i][j]);
        }
        printf("\n");
    }
}

void comp(char nums[SIZE][SIZE], int * moves, char choice) {

    int r,c;

    printf("\n\nComputer turn !\n");

        do
        {
            r = rand() % SIZE ;
            c = rand() % SIZE;


        } while (nums[r][c]  != ' ');
        

       nums[r][c] = choice;
       (*moves)++;
       sleep(SIZE);
       print_xo(nums);

}

void player(char nums[SIZE][SIZE], int * moves, char choice) {
        
        int r, c, placment;
        do
        {   
            printf("\n\nYour turn placement (1-9): ");
            int valid = scanf("%d", &placment);

            int eat;
            while ((eat = getchar()) != '\n' && eat != EOF);

            if (valid != 1)
            {
                printf("invalid input\n");
                placment = 0;
            }
            else if (placment < 1 || placment >= SIZE_PLACE) {
                printf("Invalid row or colum Enter 1 to 9.\n");
            }
            else {

                choice_to_array(placment, &r, &c);

                if (nums[r][c] != ' ') {
                    printf("Place already full retry !\n");
                }
            }
    
        } while (placment < 1 || placment >= SIZE_PLACE || nums[r][c] != ' ');

        nums[r][c] = choice;
        print_xo(nums);
        (*moves)++;
}

int main() {

    srand(time(NULL));
    
    char choice;
    int moves = 0;
    bool player_turn = rand() % 2;

    do
    {
        printf("What do u want (X or O) : ");
        int valid = scanf(" %c", &choice);

        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        if (valid != 1)
        {
            printf("invlid format!\n");
            choice = '\0';
        }else {
            if (choice != 'X' && choice != 'O') {
            printf("invalid choice \n");
        }   
    }

    } while (choice != 'X' && choice != 'O');

    char comp_sym = (choice == 'X') ? 'O' : 'X';
    char ply_sym = (choice == 'X') ? 'X' : 'O';
    
    char nums[SIZE][SIZE] = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '},
    };


    while (moves < 9)
    {

        if (player_turn)
        {
            player(nums, &moves, ply_sym);
    
            if (check(nums)) {
                printf("you win !\n");
                return 0;
            }
        
            if (moves == 9) {
                printf("draw\n");
                return 0;
            }
        }else {
            comp(nums, &moves, comp_sym);

            if (check(nums))
            {
                printf("computer win you loose !\n");
                return 0;
            }
            
            if (moves == 9)
            {
                printf("draw\n");
                return 0;
            }
        }

        player_turn = !player_turn;   

    }

    return 0;
}
