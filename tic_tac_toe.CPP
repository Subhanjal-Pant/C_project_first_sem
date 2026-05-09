#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
char board[3][3];
char name1[30], name2[30], name[30];

char player = 'X';
char computer = 'O';
void drawBoard();        /*Creates an array of size 3x3 and assigns each to ' '*/
void view();             /*Creates a tic tac toe table to demonstrate how to play*/
void drawLines();        /*Draw tic tac toe table */
int checkSpaces();       /*Checks how many empty boxes are there*/
int checkWinner();       /*Checks if anyone has won the game or not*/
int playerMove();        /*Takes input of a number from 1 to 9 from player*/
int Computer_move();     /*Generates a random number so that computer can play*/
void mark(int);          /*Marks X to the respective box*/
void computer_mark(int); /*Marks the box selected by the user*/
int playerOne();         /*Takes input from first player in two player game*/
int playerTwo();         /*Takes input from second player in two player game*/
void playerOneMark(int); /*Marks the respective box entered by the player one*/
void playerTwoMark(int);/*Marks the respective box entered by the player two*/
void Record(double); /*Saves name and score of players in a file*/
void diplayScore();  /*Displays the score board*/
int childishAI();    /*Allows computer to defend game and make win instead of randomly choosing boxes*/
int main()
{
    int choice;
    time_t initial, final;
start:
    int again;
    // clrscr();
    printf("This is tic tac toe game \n");
    printf("Press 1 to play against computer and press 2 for two player game : ");
    scanf("%d", &choice);
    if (choice == 1)
    {
        printf("\n Enter your name : ");
        scanf("%s", name);
        printf("Enter any number from 1 to 9 as given below : \n");
        initial = time(NULL);
        view();
        drawBoard();
        drawLines();
        while (checkSpaces() != 0 && checkWinner() == 0)
        {
            mark(playerMove());
            if (checkWinner() == 1)
            {
                drawLines();
                break;
            }
            computer_mark(childishAI());
            drawLines();
        }
        final = time(NULL);
        printf("\n Game completed in %lf seconds", difftime(final, initial));
        if (checkWinner() == 1)
        {
            Record(difftime(final, initial));
            printf("\n %s, you have won!", name);
        }
        else if (checkWinner() == 2)
            printf("\n Computer have won!");
        else if (checkWinner() == 0)
            printf("\n Draw!");
        getch();
        printf("\n The score board is : \n");
        diplayScore();
    }
    else if (choice == 2)
    {
        printf("Enter player one's name (X) : ");
        scanf("%s", name1);
        printf("Enter player two's name (O) : ");
        scanf("%s", name2);
        printf("Enter any number from 1 to 9 as given below : \n");
        view();
        drawBoard();
        drawLines();
        while (checkSpaces() != 0 && checkWinner() == 0)
        {
            int one, two;
            one = playerOne();
            playerOneMark(one);
            drawLines();
            if (checkSpaces() == 0 || checkWinner() == 1 || checkWinner() == 2)
                break;
            two = playerTwo();
            playerTwoMark(two);
            drawLines();
            if (checkSpaces() == 0 || checkWinner() == 1 || checkWinner() == 2)
                break;
        }
        if (checkWinner() == 1)
            printf("\n %s have won!", name1);
        else if (checkWinner() == 2)
            printf("\n %s have won!", name2);
        else if (checkWinner() == 0)
            printf("\n Draw!");
    }
    printf("\n Press 1 to play again and 2 to exit: ");
    scanf("%d", &again);
    if (again == 1)
    {
        goto start;
    }
    else
    {
        printf("\n Thanks for playing!");
    }
    getch();
    return 0;
}
//-----------------------------------------------------------
void drawBoard()
{
    int i, j;
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
            board[i][j] = ' ';
    }
}

//----------------------------------------------------
void view()
{
    printf("\n   %d| %d | %d", 1, 2, 3);
    printf("\n----|---|----\n");
    printf("   %d| %d | %d", 4, 5, 6);
    printf("\n----|---|----\n");
    printf("   %d| %d | %d", 7, 8, 9);
    printf("\n");
}
//------------------------------------------------------
void drawLines()
{
    printf("\n   %c| %c | %c", board[0][0], board[0][1], board[0][2]);
    printf("\n----|---|----\n");
    printf("   %c| %c | %c", board[1][0], board[1][1], board[1][2]);
    printf("\n----|---|----\n");
    printf("   %c| %c | %c", board[2][0], board[2][1], board[2][2]);
}
//--------------------------------------------------------------
int checkSpaces()
{
    int i, j;
    int spaces = 0;
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            if (board[i][j] == ' ')
                spaces++;
        }
    }
    return spaces;
}
int childishAI()
{
    if (board[0][0] == 'O' && board[0][1] == 'O' && board[0][2] == ' ')
        return 3;
    if (board[0][0] == 'O' && board[0][2] == 'O' && board[0][1] == ' ')
        return 2;
    if (board[0][1] == 'O' && board[0][2] == 'O' && board[0][0] == ' ')
        return 1;
    if (board[1][0] == 'O' && board[1][1] == 'O' && board[1][2] == ' ')
        return 6;
    if (board[1][0] == 'O' && board[1][2] == 'O' && board[1][1] == ' ')
        return 5;
    if (board[1][1] == 'O' && board[1][2] == 'O' && board[1][0] == ' ')
        return 4;
    if (board[2][0] == 'O' && board[2][1] == 'O' && board[2][2] == ' ')
        return 9;
    if (board[2][0] == 'O' && board[2][2] == 'O' && board[2][1] == ' ')
        return 8;
    if (board[2][1] == 'O' && board[2][2] == 'O' && board[2][0] == ' ')
        return 7;
    if (board[0][0] == 'O' && board[1][0] == 'O' && board[2][0] == ' ')
        return 7;
    if (board[0][0] == 'O' && board[2][0] == 'O' && board[1][0] == ' ')
        return 4;
    if (board[1][0] == 'O' && board[2][0] == 'O' && board[0][0] == ' ')
        return 1;
    if (board[0][1] == 'O' && board[1][1] == 'O' && board[2][1] == ' ')
        return 8;
    if (board[0][1] == 'O' && board[2][1] == 'O' && board[1][1] == ' ')
        return 5;
    if (board[1][1] == 'O' && board[2][1] == 'O' && board[0][1] == ' ')
        return 2;
    if (board[0][2] == 'O' && board[1][2] == 'O' && board[2][2] == ' ')
        return 9;
    if (board[0][2] == 'O' && board[2][2] == 'O' && board[1][2] == ' ')
        return 6;
    if (board[1][2] == 'O' && board[2][2] == 'O' && board[0][2] == ' ')
        return 3;
    if (board[0][0] == 'O' && board[1][1] == 'O' && board[2][2] == ' ')
        return 9;
    if (board[0][0] == 'O' && board[2][2] == 'O' && board[1][1] == ' ')
        return 5;
    if (board[1][1] == 'O' && board[2][2] == 'O' && board[0][0] == ' ')
        return 1;
    if (board[0][2] == 'O' && board[1][1] == 'O' && board[2][0] == ' ')
        return 7;
    if (board[0][2] == 'O' && board[2][0] == 'O' && board[1][1] == ' ')
        return 5;
    if (board[1][1] == 'O' && board[2][0] == 'O' && board[0][2] == ' ')
        return 3;
    //------------------------------------------------------------------
    if (board[0][0] == 'X' && board[0][1] == 'X' && board[0][2] == ' ')
        return 3;
    if (board[0][0] == 'X' && board[0][2] == 'X' && board[0][1] == ' ')
        return 2;
    if (board[0][1] == 'X' && board[0][2] == 'X' && board[0][0] == ' ')
        return 1;
    if (board[1][0] == 'X' && board[1][1] == 'X' && board[1][2] == ' ')
        return 6;
    if (board[1][0] == 'X' && board[1][2] == 'X' && board[1][1] == ' ')
        return 5;
    if (board[1][1] == 'X' && board[1][2] == 'X' && board[1][0] == ' ')
        return 4;
    if (board[2][0] == 'X' && board[2][1] == 'X' && board[2][2] == ' ')
        return 9;
    if (board[2][0] == 'X' && board[2][2] == 'X' && board[2][1] == ' ')
        return 8;
    if (board[2][1] == 'X' && board[2][2] == 'X' && board[2][0] == ' ')
        return 7;
    if (board[0][0] == 'X' && board[1][0] == 'X' && board[2][0] == ' ')
        return 7;
    if (board[0][0] == 'X' && board[2][0] == 'X' && board[1][0] == ' ')
        return 4;
    if (board[1][0] == 'X' && board[2][0] == 'X' && board[0][0] == ' ')
        return 1;
    if (board[0][1] == 'X' && board[1][1] == 'X' && board[2][1] == ' ')
        return 8;
    if (board[0][1] == 'X' && board[2][1] == 'X' && board[1][1] == ' ')
        return 5;
    if (board[1][1] == 'X' && board[2][1] == 'X' && board[0][1] == ' ')
        return 2;
    if (board[0][2] == 'X' && board[1][2] == 'X' && board[2][2] == ' ')
        return 9;
    if (board[0][2] == 'X' && board[2][2] == 'X' && board[1][2] == ' ')
        return 6;
    if (board[1][2] == 'X' && board[2][2] == 'X' && board[0][2] == ' ')
        return 3;
    if (board[0][0] == 'X' && board[1][1] == 'X' && board[2][2] == ' ')
        return 9;
    if (board[0][0] == 'X' && board[2][2] == 'X' && board[1][1] == ' ')
        return 5;
    if (board[1][1] == 'X' && board[2][2] == 'X' && board[0][0] == ' ')
        return 1;
    if (board[0][2] == 'X' && board[1][1] == 'X' && board[2][0] == ' ')
        return 7;
    if (board[0][2] == 'X' && board[2][0] == 'X' && board[1][1] == ' ')
        return 5;
    if (board[1][1] == 'X' && board[2][0] == 'X' && board[0][2] == ' ')
        return 3;
    else
        return Computer_move();
}
//-------------------------------------------------------------
int playerMove()
{
    int n;
    printf("\n Enter your move %s: ", name);
    scanf("%d", &n);
    return n;
}
//---------------------------------------------------------------------
int playerOne()
{
    int n;
    printf("\n Enter your move %s: ", name1);
    scanf("%d", &n);
    return n;
}
//---------------------------------------------------------------
int playerTwo()
{
    int n;
    printf("\n Enter your move %s: ", name2);
    scanf("%d", &n);
    return n;
}
void mark(int n)
{
label:
    switch (n)
    {
    case 1:
        if (board[0][0] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name);
            scanf("%d", &n);
            goto label;
        }
        board[0][0] = player;
        break;
    case 2:
        if (board[0][1] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name);
            scanf("%d", &n);
            goto label;
        }
        board[0][1] = player;
        break;
    case 3:
        if (board[0][2] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name);
            scanf("%d", &n);
            goto label;
        }
        board[0][2] = player;
        break;
    case 4:
        if (board[1][0] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name);
            scanf("%d", &n);
            goto label;
        }
        board[1][0] = player;
        break;
    case 5:
        if (board[1][1] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name);
            scanf("%d", &n);
            goto label;
        }
        board[1][1] = player;
        break;
    case 6:
        if (board[1][2] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name);
            scanf("%d", &n);
            goto label;
        }
        board[1][2] = player;
        break;
    case 7:
        if (board[2][0] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name);
            scanf("%d", &n);
            goto label;
        }
        board[2][0] = player;
        break;
    case 8:
        if (board[2][1] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name);
            scanf("%d", &n);
            goto label;
        }
        board[2][1] = player;
        break;
    case 9:
        if (board[2][2] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name);
            scanf("%d", &n);
            goto label;
        }
        board[2][2] = player;
        break;
    default:
        printf("Invalid input!");
        printf("\nEnter your move %s: ", name);
        scanf("%d", &n);
        goto label;
    }
}
//------------------------------------------------------------------
void playerOneMark(int n)
{
label:
    switch (n)
    {
    case 1:
        if (board[0][0] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name1);
            scanf("%d", &n);
            goto label;
        }
        board[0][0] = 'X';
        break;
    case 2:
        if (board[0][1] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name1);
            scanf("%d", &n);
            goto label;
        }
        board[0][1] = 'X';
        break;
    case 3:
        if (board[0][2] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name1);
            scanf("%d", &n);
            goto label;
        }
        board[0][2] = 'X';
        break;
    case 4:
        if (board[1][0] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name1);
            scanf("%d", &n);
            goto label;
        }
        board[1][0] = 'X';
        break;
    case 5:
        if (board[1][1] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name1);
            scanf("%d", &n);
            goto label;
        }
        board[1][1] = 'X';
        break;
    case 6:
        if (board[1][2] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name1);
            scanf("%d", &n);
            goto label;
        }
        board[1][2] = 'X';
        break;
    case 7:
        if (board[2][0] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name1);
            scanf("%d", &n);
            goto label;
        }
        board[2][0] = 'X';
        break;
    case 8:
        if (board[2][1] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name1);
            scanf("%d", &n);
            goto label;
        }
        board[2][1] = 'X';
        break;
    case 9:
        if (board[2][2] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name1);
            scanf("%d", &n);
            goto label;
        }
        board[2][2] = 'X';
        break;
    default:
        printf("Invalid input!");
        printf("\nEnter your move %s: ", name1);
        scanf("%d", &n);
        goto label;
    }
}
//--------------------------------------------------------------
void playerTwoMark(int n)
{
label:
    switch (n)
    {
    case 1:
        if (board[0][0] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name2);
            scanf("%d", &n);
            goto label;
        }
        board[0][0] = 'O';
        break;
    case 2:
        if (board[0][1] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name2);
            scanf("%d", &n);
            goto label;
        }
        board[0][1] = 'O';
        break;
    case 3:
        if (board[0][2] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name2);
            scanf("%d", &n);
            goto label;
        }
        board[0][2] = 'O';
        break;
    case 4:
        if (board[1][0] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name2);
            scanf("%d", &n);
            goto label;
        }
        board[1][0] = 'O';
        break;
    case 5:
        if (board[1][1] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name2);
            scanf("%d", &n);
            goto label;
        }
        board[1][1] = 'O';
        break;
    case 6:
        if (board[1][2] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name2);
            scanf("%d", &n);
            goto label;
        }
        board[1][2] = 'O';
        break;
    case 7:
        if (board[2][0] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name2);
            scanf("%d", &n);
            goto label;
        }
        board[2][0] = 'O';
        break;
    case 8:
        if (board[2][1] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name2);
            scanf("%d", &n);
            goto label;
        }
        board[2][1] = 'O';
        break;
    case 9:
        if (board[2][2] != ' ')
        {
            printf("\n Invalid move!");
            printf("\nEnter your move %s: ", name2);
            scanf("%d", &n);
            goto label;
        }
        board[2][2] = 'O';
        break;
    default:
        printf("Invalid input!");
        printf("\nEnter your move %s: ", name2);
        scanf("%d", &n);
        goto label;
    }
}
int checkWinner()
{
    if (board[0][0] == 'X' && board[0][1] == 'X' && board[0][2] == 'X')
        return 1;
    else if (board[1][0] == 'X' && board[1][1] == 'X' && board[1][2] == 'X')
        return 1;
    else if (board[2][0] == 'X' && board[2][1] == 'X' && board[2][2] == 'X')
        return 1;
    else if (board[0][0] == 'X' && board[1][0] == 'X' && board[2][0] == 'X')
        return 1;
    else if (board[0][1] == 'X' && board[1][1] == 'X' && board[2][1] == 'X')
        return 1;
    else if (board[0][2] == 'X' && board[1][2] == 'X' && board[2][2] == 'X')
        return 1;
    else if (board[0][0] == 'X' && board[1][1] == 'X' && board[2][2] == 'X')
        return 1;
    else if (board[0][2] == 'X' && board[1][1] == 'X' && board[2][0] == 'X')
        return 1;
    if (board[0][0] == 'O' && board[0][1] == 'O' && board[0][2] == 'O')
        return 2;
    else if (board[1][0] == 'O' && board[1][1] == 'O' && board[1][2] == 'O')
        return 2;
    else if (board[2][0] == 'O' && board[2][1] == 'O' && board[2][2] == 'O')
        return 2;
    else if (board[0][0] == 'O' && board[1][0] == 'O' && board[2][0] == 'O')
        return 2;
    else if (board[0][1] == 'O' && board[1][1] == 'O' && board[2][1] == 'O')
        return 2;
    else if (board[0][2] == 'O' && board[1][2] == 'O' && board[2][2] == 'O')
        return 2;
    else if (board[0][0] == 'O' && board[1][1] == 'O' && board[2][2] == 'O')
        return 2;
    else if (board[0][2] == 'O' && board[1][1] == 'O' && board[2][0] == 'O')
        return 2;
    else
        return 0;
}
//----------------------------------------------------------------------
int Computer_move()
{
    int n;
    srand(time(0));
    n = rand() % 9 + 1;
    return n;
}
//---------------------------------------------------------------------------
void computer_mark(int n)
{
    if (checkSpaces() == 0)
    {
        if (checkWinner() != 1 || checkWinner() != 2)
            return;
        else
            printf("\n Draw \n");
    }
    if (checkWinner() == 1 || checkWinner() == 2)
        return;
label:
    switch (n)
    {
    case 1:
        if (board[0][0] != ' ')
        {
            n = Computer_move();
            goto label;
        }
        board[0][0] = computer;
        break;
    case 2:
        if (board[0][1] != ' ')
        {
            n = Computer_move();
            goto label;
        }
        board[0][1] = computer;
        break;
    case 3:
        if (board[0][2] != ' ')
        {
            n = Computer_move();
            goto label;
        }
        board[0][2] = computer;
        break;
    case 4:
        if (board[1][0] != ' ')
        {
            n = Computer_move();
            goto label;
        }
        board[1][0] = computer;
        break;
    case 5:
        if (board[1][1] != ' ')
        {
            n = Computer_move();
            goto label;
        }
        board[1][1] = computer;
        break;
    case 6:
        if (board[1][2] != ' ')
        {
            n = Computer_move();
            goto label;
        }
        board[1][2] = computer;
        break;
    case 7:
        if (board[2][0] != ' ')
        {
            n = Computer_move();
            goto label;
        }
        board[2][0] = computer;
        break;
    case 8:
        if (board[2][1] != ' ')
        {
            n = Computer_move();
            goto label;
        }
        board[2][1] = computer;
        break;
    case 9:
        if (board[2][2] != ' ')
        {
            n = Computer_move();
            goto label;
        }
        board[2][2] = computer;
        break;
    default:
        break;
    }
}
//--------------------------------------------------------
void Record(double score)
{
    FILE *fptr;
    fptr = fopen("Record.txt", "a");
    fprintf(fptr, "%s: ", name);
    fprintf(fptr, "%.2f seconds \n", score);
    fclose(fptr);
}
//------------------------------------------------------
void diplayScore()
{
    char c;
    FILE *ftr;
    ftr = fopen("Record.txt", "r");
    c = fgetc(ftr);
    while (c != EOF)
    {
        printf("%c", c);
        c = fgetc(ftr);
    }
}
