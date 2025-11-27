#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 24
#define GRAVITY 0.4
#define JUMP_STRENGTH -1.5
#define PIPE_WIDTH 5
#define PIPE_GAP 8
#define PIPE_SPEED 1
#define KEY_ESC 27

typedef struct {
    float x, y;
    float velocity;
    int alive;
} Bird;

typedef struct {
    int x;
    int top_height;
    int bottom_height;
    int passed;
} Pipe;

Bird bird;
Pipe pipes[3];
int score = 0;
int game_over = 0;
int game_started = 0;

void init_game() {
    bird.x = WIDTH / 4;
    bird.y = HEIGHT / 2;
    bird.velocity = 0;
    bird.alive = 1;
    
    // initialize pipes
    for (int i = 0; i < 3; i++) {
        pipes[i].x = WIDTH + (i * (WIDTH / 3));
        pipes[i].top_height = rand() % (HEIGHT - PIPE_GAP - 4) + 2;
        pipes[i].bottom_height = HEIGHT - pipes[i].top_height - PIPE_GAP;
        pipes[i].passed = 0;
    }
    
    score = 0;
    game_over = 0;
    game_started = 0;
}

void update_bird() {
    if (!bird.alive) return;
    
    bird.velocity += GRAVITY;
    bird.y += bird.velocity;
    
    // check boundary collision
    if (bird.y < 0) {
        bird.y = 0;
        bird.alive = 0;
        game_over = 1;
    }
    if (bird.y >= HEIGHT) {
        bird.y = HEIGHT - 1;
        bird.alive = 0;
        game_over = 1;
    }
}

void update_pipes() {
    for (int i = 0; i < 3; i++) {
        pipes[i].x -= PIPE_SPEED;
        
        // if pipe out of screen, reset it
        if (pipes[i].x + PIPE_WIDTH < 0) {
            pipes[i].x = WIDTH;
            pipes[i].top_height = rand() % (HEIGHT - PIPE_GAP - 4) + 2;
            pipes[i].bottom_height = HEIGHT - pipes[i].top_height - PIPE_GAP;
            pipes[i].passed = 0;
        }
        
        // check score
        if (!pipes[i].passed && pipes[i].x + PIPE_WIDTH < bird.x) {
            pipes[i].passed = 1;
            score++;
        }
    }
}

int check_collision() {
    int bird_x = (int)bird.x;
    int bird_y = (int)bird.y;
    
    for (int i = 0; i < 3; i++) {
        if (bird_x >= pipes[i].x && bird_x <= pipes[i].x + PIPE_WIDTH) {
            if (bird_y < pipes[i].top_height || bird_y >= HEIGHT - pipes[i].bottom_height) {
                return 1;
            }
        }
    }
    return 0;
}

void jump() {
    if (bird.alive) {
        bird.velocity = JUMP_STRENGTH;
    }
}

void draw() {
    clear(); //clear the screen
    
    // draw boundary
    for (int i = 0; i < WIDTH; i++) { //draw the top and bottom boundaries
        //mvprintw(int y, int x, const char *fmt, ...);
        mvprintw(0, i, "-"); 
        mvprintw(HEIGHT - 1, i, "-");
    }
    for (int i = 0; i < HEIGHT; i++) { //draw the left and right boundaries
        mvprintw(i, 0, "|");
        mvprintw(i, WIDTH - 1, "|");
    }
    
    // draw pipes
    for (int i = 0; i < 3; i++) {
        // top pipe
        for (int j = 0; j < pipes[i].top_height; j++) {
            for (int k = 0; k < PIPE_WIDTH; k++) {
                if (pipes[i].x + k >= 1 && pipes[i].x + k < WIDTH - 1) {
                    mvprintw(j + 1, pipes[i].x + k, "#");
                }
            }
        }
        
        // bottom pipe
        for (int j = 0; j < pipes[i].bottom_height; j++) {
            for (int k = 0; k < PIPE_WIDTH; k++) {
                if (pipes[i].x + k >= 1 && pipes[i].x + k < WIDTH - 1) {
                    mvprintw(HEIGHT - pipes[i].bottom_height + j - 1, pipes[i].x + k, "#");
                }
            }
        }
    }
    
    // draw bird
    if (bird.alive) {
        int bird_x = (int)bird.x;
        int bird_y = (int)bird.y;
        if (bird_x >= 1 && bird_x < WIDTH - 1 && bird_y >= 1 && bird_y < HEIGHT - 1) {
            mvprintw(bird_y, bird_x, "C");
        }
    }
    
    // show score
    mvprintw(1, 2, "Score: %d", score);
    
    // show game over message
    if (game_over) {
        int start_x = WIDTH / 2 - 11; 
        mvprintw(HEIGHT / 2 - 1, start_x, "Game Over!");
        mvprintw(HEIGHT / 2, start_x, "Final Score: %d", score);
        mvprintw(HEIGHT / 2 + 1, start_x, "Press 'r' or 'SPACE' to restart");
        mvprintw(HEIGHT / 2 + 2, start_x, "Press 'q' or 'ESC' to quit");
    } else if (!game_started) {
        int start_x = WIDTH / 2 - 11; 
        mvprintw(HEIGHT / 2 - 1, start_x, "Welcome to Flappy Bird");
        mvprintw(HEIGHT / 2, start_x, "Press SPACE to jump");
        mvprintw(HEIGHT / 2 + 1, start_x, "Press 'q' or 'ESC' to quit");
    }
    
    refresh(); //must be  called  to  get  actual  output  to the terminal
}

int main() {
    srand(time(NULL));//for random pipe generation
    
    // initialize ncurses
    initscr(); 
    cbreak(); //disables line buffering  and  erase  and kill  character  processing (for instant input)
    noecho(); //don't echo input characters
    curs_set(0); //adjusts the cursor visibility to "invisible(0)"

    //A window called stdscr
    nodelay(stdscr, TRUE); //configures  the  input  character  reading function to be non-blocking for window win (TRUE means non-blocking)
    keypad(stdscr, TRUE); //enables  recognition of a terminal's function keys (for arrow keys)
    
    init_game();
    
    int ch;
    while (1) {
        ch = getch();
        
        if (ch == 'q' || ch == 'Q' || ch == KEY_ESC) {
            break;
        }
        
        if (ch == 'r' || ch == 'R' || ch == ' ') {
            if (game_over) {
                init_game();
            }
        }
        
        if (ch == ' ' || ch == KEY_UP) { //press space or up arrow to jump
            if (!game_over) {
                game_started = 1;
                jump();
            }
        }
        
        if (!game_over) {
            update_bird();
            update_pipes();
            
            if (check_collision()) {
                bird.alive = 0;
                game_over = 1;
            }
        }
        
        draw();
        usleep(50000); // about 20 FPS
    }
    
    endwin();//program should  call endwin before exiting the  application
    return 0;
}