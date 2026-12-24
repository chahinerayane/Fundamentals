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
        choice--;

        *r = choice / SIZE;
        *c = choice % SIZE;
    
}

int array_to_choice(int r, int c) {
    return (r * SIZE) + c + 1;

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


void free_placemet_algo(char structure[3][3], int * r, int * c) {

    int d = 0, placement, empty[9];

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (structure[i][j] == ' ')
            {
                empty[d] = array_to_choice(i, j);
                d++;
            }
        }
        
    }

    placement = rand() % d;
    choice_to_array(empty[placement], r, c);
}

void comp(char structure[SIZE][SIZE], int * moves, char choice) {

    int r,c, placement;

    printf("\n\nComputer turn !\n");
 
    free_placemet_algo(structure, &r, &c);

    structure[r][c] = choice;
    (*moves)++;
    sleep(SIZE);
    print_xo(structure);

}

void player(char structure[SIZE][SIZE], int * moves, char choice) {
        
        int r = 0, c = 0, placment;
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

                if (structure[r][c] != ' ') {
                    printf("Place already full retry !\n");
                }
            }
    
        } while (placment < 1 || placment >= SIZE_PLACE || structure[r][c] != ' ');

        structure[r][c] = choice;
        print_xo(structure);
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
    
    char structure[SIZE][SIZE] = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '},
    };


    while (moves < 9)
    {

        if (player_turn)
        {
            player(structure, &moves, ply_sym);
    
            if (check(structure)) {
                printf("you win !\n");
                return 0;
            }
        
            if (moves == 9) {
                printf("draw\n");
                return 0;
            }
        }else {
            comp(structure, &moves, comp_sym);

            if (check(structure))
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
