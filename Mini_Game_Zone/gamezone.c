#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ========================= GLOBALS =========================
char board[3][3];
char player1[30], player2[30];
char AIName[] = "AI BOT";
char HUMAN = 'X';
char AI = 'O';
int scoreHuman=0, scoreAI=0;
int scoreP1=0, scoreP2=0;
int scoreDraw=0;
int winType=0, winIndex=0;

// ========================= FUNCTION PROTOTYPES =========================
void initBoard();
void printBoard();
int checkWin(char m);
int isDraw();
void playerMove(char mark, char name[]);
void AI_Move();
void celebrate(char name[]);
void playGamePvAI();
void playGamePvP();
void showFinalScoreBoard();
void ticTacToeMenu();
void rockPaperScissors();
void numberGuessingGame();
void hangmanGame();
void coinTossGame();

// ========================= TIC-TAC-TOE FUNCTIONS =========================
void initBoard() {
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            board[i][j]=' ';
}

void printBoard() {
    system("cls"); // system("clear") for Linux/Mac
    printf("\n    1   2   3\n");
    for(int i=0;i<3;i++){
        printf(" %d  ", i+1);
        for(int j=0;j<3;j++){
            printf("%c", board[i][j]);
            if(j<2) printf(" | ");
        }
        printf("\n");
        if(i<2) printf("   ---+---+---\n");
    }
    printf("\n");
}

int checkWin(char m){
    for(int i=0;i<3;i++){
        if(board[i][0]==m && board[i][1]==m && board[i][2]==m){winType=1; winIndex=i; return 1;}
        if(board[0][i]==m && board[1][i]==m && board[2][i]==m){winType=2; winIndex=i; return 1;}
    }
    if(board[0][0]==m && board[1][1]==m && board[2][2]==m){winType=3; return 1;}
    if(board[0][2]==m && board[1][1]==m && board[2][0]==m){winType=4; return 1;}
    return 0;
}

int isDraw(){
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            if(board[i][j]==' ') return 0;
    return 1;
}

void playerMove(char mark, char name[]){
    int r,c;
    char dash;
    printf("%s enter row-column (1-3)-(1-3) like 1-3: ", name);
    scanf("%d%c%d",&r,&dash,&c);
    if(dash!='-'){printf("Invalid format! Use dash like 1-3\n"); playerMove(mark,name); return;}
    r--; c--;
    if(r>=0 && r<3 && c>=0 && c<3 && board[r][c]==' ') board[r][c]=mark;
    else {printf("Invalid move! Try again.\n"); playerMove(mark,name);}
}

void AI_Move(){
    int r,c;
    do{
        r=rand()%3; c=rand()%3;
    }while(board[r][c]!=' ');
    board[r][c]=AI;
}

void celebrate(char name[]){
    system("cls");
    printf("\n*********************************************\n");
    printf("*                                           *\n");
    printf("*            CONGRATULATIONS!               *\n");
    printf("*                                           *\n");
    printf("*             %s IS THE WINNER!            *\n",name);
    printf("*                                           *\n");
    printf("*********************************************\n\n");
    if(winType==1) printf(">>> Winning Pattern : ROW %d\n",winIndex+1);
    else if(winType==2) printf(">>> Winning Pattern : COLUMN %d\n",winIndex+1);
    else if(winType==3) printf(">>> Winning Pattern : MAIN DIAGONAL\n");
    else if(winType==4) printf(">>> Winning Pattern : ANTI DIAGONAL\n");
    printf("\n### AMAZING MOVE! WELL PLAYED! ###\n");
    printf("### TIC TAC TOE CHAMPION ###\n\n");
    printf("Press Enter to continue...");
    getchar(); getchar();
}

void playGamePvAI(){
    initBoard();
    while(1){
        printBoard();
        playerMove(HUMAN,player1);
        if(checkWin(HUMAN)){printBoard(); celebrate(player1); scoreHuman++; break;}
        if(isDraw()){printBoard(); printf("Match Draw!\n"); scoreDraw++; break;}
        printBoard();
        AI_Move();
        if(checkWin(AI)){printBoard(); celebrate(AIName); scoreAI++; break;}
        if(isDraw()){printBoard(); printf("Match Draw!\n"); scoreDraw++; break;}
    }
}

void playGamePvP(){
    initBoard();
    while(1){
        printBoard();
        playerMove('X',player1);
        if(checkWin('X')){printBoard(); celebrate(player1); scoreP1++; break;}
        if(isDraw()){printBoard(); printf("Match Draw!\n"); scoreDraw++; break;}
        printBoard();
        playerMove('O',player2);
        if(checkWin('O')){printBoard(); celebrate(player2); scoreP2++; break;}
        if(isDraw()){printBoard(); printf("Match Draw!\n"); scoreDraw++; break;}
    }
}

void showFinalScoreBoard(){
    printf("\n\n========= FINAL SCORE BOARD =========\n");
    if(scoreHuman>0 || scoreAI>0){
        printf("\nPlayer vs AI:\n");
        printf("%-12s : %d Wins\n",player1,scoreHuman);
        printf("%-12s : %d Wins\n",AIName,scoreAI);
    }
    if(scoreP1>0 || scoreP2>0){
        printf("\nPlayer vs Player:\n");
        printf("%-12s : %d Wins\n",player1,scoreP1);
        printf("%-12s : %d Wins\n",player2,scoreP2);
    }
    printf("\nDraw Matches : %d\n",scoreDraw);
    printf("===================================\n");
}

void ticTacToeMenu(){
    int choice,again;
    do{
        printf("\n====== TIC TAC TOE ======\n");
        printf("1. Player vs Player\n2. Player vs AI\n3. Back to Game Zone\nEnter choice: ");
        scanf("%d",&choice);
        if(choice==1){
            printf("Enter Player 1 Name: "); scanf("%s",player1);
            printf("Enter Player 2 Name: "); scanf("%s",player2);
            playGamePvP();
        }
        else if(choice==2){
            printf("Enter Your Name: "); scanf("%s",player1);
            playGamePvAI();
        }
        else if(choice==3) break;
        else printf("Invalid choice!\n");

        printf("\n1. Back to Tic-Tac-Toe Menu\n2. Back to Game Zone\nEnter choice: "); scanf("%d",&again);
        if(again==2) break;

    }while(1);
    showFinalScoreBoard();
}

// ========================= OTHER GAMES =========================
void rockPaperScissors(){
    int mode;
    printf("\n=== Rock Paper Scissors ===\n");
    printf("1. Player vs Player\n2. Player vs AI\nEnter mode: "); scanf("%d",&mode);

    int rounds; printf("How many rounds? "); scanf("%d",&rounds);

    int player1Score=0, player2Score=0;

    for(int i=1;i<=rounds;i++){
        int aiChoice=-1;
        char choice1[10], choice2[10];

        printf("\nRound %d\n",i);

        printf("Player 1 enter rock/paper/scissors: "); scanf("%s",choice1);

        int p1=-1;
        if(strcmp(choice1,"rock")==0) p1=0;
        else if(strcmp(choice1,"paper")==0) p1=1;
        else if(strcmp(choice1,"scissors")==0) p1=2;
        else {printf("Invalid move! Round skipped.\n"); continue;}

        int p2=-1;

        if(mode==1){
            printf("Player 2 enter rock/paper/scissors: "); scanf("%s",choice2);
            if(strcmp(choice2,"rock")==0) p2=0;
            else if(strcmp(choice2,"paper")==0) p2=1;
            else if(strcmp(choice2,"scissors")==0) p2=2;
            else {printf("Invalid move! Round skipped.\n"); continue;}
        } else {
            aiChoice=rand()%3; p2=aiChoice;
            printf("AI chooses %s\n", aiChoice==0?"rock":aiChoice==1?"paper":"scissors");
        }

        if(p1==p2) printf("Draw!\n");
        else if((p1==0 && p2==2)||(p1==1 && p2==0)||(p1==2 && p2==1)){
            printf("Player 1 wins this round!\n"); player1Score++;
        } else {
            printf("%s wins this round!\n", mode==1?"Player 2":"AI"); player2Score++;
        }
    }
    printf("\nFinal Score: Player 1: %d %s: %d\n",player1Score, mode==1?"Player 2":"AI", player2Score);
    printf("Press Enter to continue..."); getchar(); getchar();
}

void numberGuessingGame(){
    int number, guess, attempts=0;
    number=rand()%100+1;
    printf("\n=== Number Guessing Game ===\nGuess a number between 1-100\n");
    do{
        printf("Enter guess: "); scanf("%d",&guess); attempts++;
        if(guess<number) printf("Hint: Your guess is too low!\n");
        else if(guess>number) printf("Hint: Your guess is too high!\n");
        else printf("Correct! You guessed in %d attempts!\n",attempts);
    }while(guess!=number);
    printf("Press Enter to continue..."); getchar(); getchar();
}

void hangmanGame(){
    char *words[]={"dog","apple","car","elephant"};
    char *hints[]={"It's an animal that barks","It's a fruit","It runs on roads","It's a big animal with trunk"};
    int n=rand()%4;
    char word[20]; strcpy(word, words[n]);
    char display[20]; int len=strlen(word);
    for(int i=0;i<len;i++) display[i]='_'; display[len]='\0';
    int wrong=0;
    char guessed[26]; int gCount=0;

    printf("\n=== Hangman Game ===\nHint: %s\n",hints[n]);

    while(1){
        printf("Word: %s\n",display);
        printf("Enter a letter: "); char ch; scanf(" %c",&ch);

        int correct=0;
        for(int i=0;i<len;i++){
            if(word[i]==ch){display[i]=ch; correct=1;}
        }
        if(!correct){printf("Wrong guess!\n"); wrong++;}
        guessed[gCount++]=ch;
        if(strcmp(display,word)==0){printf("You guessed the word: %s\n",word); break;}
        if(wrong>=6){printf("Game Over! Word was: %s\n",word); break;}
    }
    printf("Press Enter to continue..."); getchar(); getchar();
}

void coinTossGame(){
    printf("\n=== Coin Toss ===\nGuess (H/T): "); char guess; scanf(" %c",&guess);
    int toss=rand()%2; char result=toss==0?'H':'T';
    printf("Coin shows: %c\n",result);
    if(guess==result) printf("You won!\n");
    else printf("You lost!\n");
    printf("Press Enter to continue..."); getchar(); getchar();
}

// ========================= MAIN =========================
int main(){
    int choice;
    srand(time(0));
    do{
        printf("\n===== MINI GAME ZONE =====\n");
        printf("1. Tic-Tac-Toe\n2. Rock-Paper-Scissors\n3. Number Guessing Game\n4. Hangman\n5. Coin Toss\n6. Exit\n");
        printf("Enter your choice: "); scanf("%d",&choice);
        switch(choice){
            case 1: ticTacToeMenu(); break;
            case 2: rockPaperScissors(); break;
            case 3: numberGuessingGame(); break;
            case 4: hangmanGame(); break;
            case 5: coinTossGame(); break;
            case 6: printf("Thanks for playing!\n"); break;
            default: printf("Invalid choice!\n");
        }
    }while(choice!=6);
    return 0;
}
