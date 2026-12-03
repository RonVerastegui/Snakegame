#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

//snake.c 

//Authors: Ronny Verastegui, Jamir Freeman

#define PIT_HEIGHT 20 //Rows inside the border
#define PIT_WIDTH 40 //Columns inside the border 
#define SNAKE_MAXL 100 // snake maximum length
#define WIN_LENGTH (PIT_HEIGHT + PIT_WIDTH + 2) //Half the perimeter of the border

//Have the position inside the pit
typedef struct position{
    int x;
    int y;
} Position;

WINDOW *pit;

Position direction;
Position food;

int score = 0;

struct position snake[SNAKE_MAXL];
int snake_length = 3; // How snake normally start is with 3ish pieces which would give in the beginning

//this function is to simply create start of the screen
void init_screen(){
    initscr(); 
    cbreak(); // send the keys to the program

    noecho(); // this will prevent display of characters that user inputs or types
    keypad(stdscr, true);// this allow arrow keys be read as key_UP, or like key_down instead of it being ASCII
    nodelay(stdscr, true); //Allows the snake to keep moving without waiting for user input
    curs_set(0); // hide cursor
}
void drawborder(){
    int start_y = (LINES - (PIT_HEIGHT + 2)) /2;
    int start_x = (COLS - (PIT_WIDTH + 2)) /2;

    pit = newwin(PIT_HEIGHT + 2, PIT_WIDTH + 2, start_y, start_x); // creates the window

    //much cleaner boreder does the pit justice
    mvwaddch(pit, 0, 0, ACS_ULCORNER);  //upper left
    mvwaddch(pit, 0, PIT_WIDTH + 1, ACS_URCORNER); //Upper right
    mvwaddch(pit, PIT_HEIGHT + 1, 0, ACS_LLCORNER);   //Lower left
    mvwaddch(pit, PIT_HEIGHT + 1, PIT_WIDTH + 1, ACS_LRCORNER);   //Lower right

    //Top and bottom lines between corners
    for(int i = 1; i<= PIT_WIDTH; i++){
        mvwaddch(pit, 0, i, ACS_HLINE);
        mvwaddch(pit, PIT_HEIGHT + 1, i, ACS_HLINE);
    }

    //left and right sides between the corners
    for(int i =1; i<= PIT_HEIGHT; i++){
        mvwaddch(pit, i, 0, ACS_VLINE);
        mvwaddch(pit, i, PIT_WIDTH + 1, ACS_VLINE);
    }

    wrefresh(pit);

}

//Check if the head of the snake touches its own body
int self_collision(){
    for(int i = 1; i < snake_length; i++){
        if(snake[0].x == snake[i].x &&
           snake[0].y == snake[i].y){
            return 1;
        }
    }

    return 0;
}

void in_snake(){
    for(int i = 0; i < snake_length; i++){
        snake[i].x = PIT_WIDTH / 2 - i;
        snake[i].y = PIT_HEIGHT / 2;
    }

    //Have the snake initially move to the right
    direction.x = 1;
    direction.y = 0;
}

void draw_snake(){
    for(int i = 0; i < snake_length; i++){
        if(i ==0){
            mvwaddch(pit, snake[i].y, snake[i].x, '0'); //The head
        }
        else{
            mvwaddch(pit, snake[i].y, snake[i].x, 'o');//the body
        }


    }

    wrefresh(pit);
}

//Generate food at a random position inside the pit
void generate_food(){
    int occupied;

    do {
        occupied = 0;
        food.x = rand() % PIT_WIDTH + 1;
        food.y = rand() % PIT_HEIGHT + 1;

        //Prevent food from spawning on the snake
        for(int i = 0; i < snake_length; i++){
            if(food.x == snake[i].x && food.y == snake[i].y){
                occupied = 1;
            }
        }
    } while(occupied);
}

void end_screen(){
    delwin(pit); 
    endwin();
}


int main(){

    int ch; //this holds the key the user pressed

    init_screen();// calls the function

    //Generate different random food positions each game
    srand(time(NULL));

    //Make sure the terminal is large enough for the game
    if(LINES < PIT_HEIGHT + 6 || COLS < PIT_WIDTH + 2){
        endwin();
        printf("Enlarge the terminal and try again.\n");
        return 1;
    }

    mvprintw(0,0,"Sliter.io Solo - press q to quit"); //show up on the top game name and how to leave simply stuff
    //We are gonna have this enable so when the user is bored they simply can press q to leave

    //Display the player's current score
    mvprintw(1,0,"Score: %d", score);

    refresh();
    drawborder();

    in_snake();
    draw_snake(); //displaying the snake

    generate_food();

    //Draw the food inside the pit
    mvwaddch(pit, food.y, food.x, '@');
    wrefresh(pit);

    while((ch = getch()) != 'q'){

        //Change direction depending on which arrow key the user presses
        //The snake cannot turn in the opposite direction
        if(ch == KEY_LEFT && direction.x == 0){
            direction.x = -1;
            direction.y = 0;
        }
        else if(ch == KEY_RIGHT && direction.x == 0){
            direction.x = 1;
            direction.y = 0;
        }
        else if(ch == KEY_UP && direction.y == 0){
            direction.x = 0;
            direction.y = -1;
        }
        else if(ch == KEY_DOWN && direction.y == 0){
            direction.x = 0;
            direction.y = 1;
        }

        Position tail = snake[snake_length - 1];

        //Erase the last segment of the snake
        mvwaddch(pit, snake[snake_length - 1].y,
                snake[snake_length - 1].x, ' ');

        //Move the body segments
        for(int i = snake_length - 1; i > 0; i--){
            snake[i] = snake[i - 1];
        }

        //Update the position of the head
        snake[0].x += direction.x;
        snake[0].y += direction.y;

        //End the game if the snake hits the border
        if(snake[0].x < 1 || snake[0].x > PIT_WIDTH ||
        snake[0].y < 1 || snake[0].y > PIT_HEIGHT){
            break;
        }

        //End the game if the snake hits its own body
        if(self_collision()){
            break;
        }

        //Check if the snake has eaten the food
        //Increase the score and generate new food
        if(snake[0].x == food.x && snake[0].y == food.y){
            score++;

            //Increase the length of the snake without exceeding the maximum
            if(snake_length < SNAKE_MAXL){
                snake[snake_length] = tail;
                snake_length++;
            }

            //End the game when the snake reaches the winning length
            if(snake_length == WIN_LENGTH){
                break;
            }

            generate_food();
        }

        //Update the score on the screen
        mvprintw(1,0,"Score: %d", score);
        refresh();

        //Draw the snake and food at their current positions
        draw_snake();
        mvwaddch(pit, food.y, food.x, '@');
        wrefresh(pit);

        //Control the speed of the snake
        usleep(100000);
    }

    end_screen();

    //Display whether the player won or lost
    if(snake_length == WIN_LENGTH){
        printf("You Win!\n");
    }
    else if(ch != 'q'){
        printf("Game Over!\n");
    }
    printf("Final Score: %d\n", score);

    return 0;
}