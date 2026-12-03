#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <ncurses.h>

//snake.c 

//Authors: Ronny Verastegui, Jamir Freeman

#define PIT_HEIGHT 20 //Rows inside the border
#define PIT_WIDTH 40 //Columns inside the border 
#define SNAKE_MAXL 100 // snake maximum length

//have the position inside the pit
//x is for column and y is for the row
struct position{
    int x;
    int y;
};
WINDOW *pit; //A window that will hold the the snake pit 

struct position snake[SNAKE_MAXL];
int snake_length = 3; // How snake normally start is with 3ish pieces which would give in the beginning



//this function is to simply create start of the screen
void init_screen(){
    initscr(); 
    cbreak(); // send the keys to the program

    noecho(); // this will prevent display of characters that user inputs or types
    keypad(stdscr, true);// this allow arrow keys be read as key_UP, or like key_down instead of it being ASCII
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
void in_snake(){
    for(int i =0; i < snake_length; i++){

        snake[i].x = PIT_WIDTH / 2 - i;
        snake[i].y = PIT_HEIGHT /2;
    }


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

void end_screen(){
    delwin(pit); 
    endwin();
}


int main(){

    int ch; //this holds the key the user pressed

    init_screen();// calls the function 


    mvprintw(0,0,"Sliter.io Solo - press q to quit"); //show up on the top game name and how to leave simply stuff
    //We are gonna have this enable so when the user is bored they simply can press q to leave

    refresh();
    drawborder();
    in_snake();
    draw_snake(); //displaying the snake

    while((ch = getch()) != 'q'){

    }

    end_screen();
    return 0;
}