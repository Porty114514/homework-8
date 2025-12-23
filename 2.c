#include<ncurses.h>
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<time.h>
#include<stdbool.h>
#define WIDTH 60
#define HEIGHT 30
typedef struct snakenode{
        int x;
        int y;
        struct snakenode *next;
}snakenode;
snakenode *snakehead = NULL;
snakenode *food = NULL;
int dir;
int score = 0;
snakenode* createnode(int x,int y){
        snakenode *node = (snakenode*)malloc(sizeof(snakenode));
        node->x = x;
        node->y = y;
        node->next = NULL;
        return node;
}
void initsnake(){
        snakenode *temp = snakehead;
        while(temp != NULL){
                snakenode *next = temp->next;
                free(temp);
                temp = next;
        }
        snakehead = createnode(WIDTH/2,HEIGHT/2);
        snakehead->next = createnode(WIDTH/2 - 1,HEIGHT/2);
        snakehead->next->next = createnode(WIDTH/2 - 2,HEIGHT/2);
        dir = 4;
}
int last_food_x = -1;
int last_food_y = -1;
void createfood(){
        if(food != NULL){
                last_food_x = food->x;
                last_food_y = food->y;
                free(food);
                food = NULL;
        }
        bool flag;
        do{
                flag = false;
                int x = 1 + rand() % (WIDTH - 2);
                int y = 1 + rand() % (HEIGHT - 2);
                if(x == last_food_x && y == last_food_y){
                        flag = true;
                        continue;
                }
                snakenode *temp = snakehead;
                while(temp != NULL){
                        if(temp->x == x && temp->y == y){
                                flag = true;
                                break;
                        }
                        temp = temp->next;
                }
                if(!flag){
                        food = createnode(x,y);
                }
        }while(flag);
}
void drawmap(){
        clear();
        for(int i = 0;i<=WIDTH;i++){
                mvprintw(0,i,"#");
        }
        for(int i = 0;i<=WIDTH;i++){
                mvprintw(HEIGHT,i,"#");
        }
        for(int i = 0;i<=HEIGHT;i++){
                mvprintw(i,0,"#");
                mvprintw(i,WIDTH,"#");
        }
        for(int i = 0;i<WIDTH;i++){
                for(int j = 0;j<HEIGHT;j++){
                        snakenode *temp = snakehead;
                        bool snake = false;
                        while(temp != NULL){
                                if(temp->x == i && temp->y == j){
                                        snake = true;
                                        break;
                                }
                                temp = temp->next;
                        }
                        if(snake){
                                mvprintw(j,i,"O");
                        }else if(food != NULL && food->x == i && food->y == j){
                                mvprintw(j,i,"*");
                        }else{
                                mvprintw(j,i," ");
                        }
                }
        }
        mvprintw(HEIGHT+1,0,"score:%d | control：W up D right S down A left  | ESC out",score);
        refresh();
}
void keycontrol(){
        int key = getch();
        switch(key){
                case'w':case'W':
                        if(dir != 2){
                                dir = 1;
                        }
                        break;
                case's':case'S':
                        if(dir != 1){
                                dir = 2;
                        }
                        break;
                case'a':case'A':
                        if(dir != 4){
                                dir = 3;
                        }
                        break;
                case'd':case'D':
                        if(dir != 3){
                                dir = 4;
                        }
                        break;
                case 27:
                        endwin();
                        exit(0);
        }
}
bool movesnake(){
        int newx = snakehead->x;
        int newy = snakehead->y;
        switch(dir){
                case 1:
                        newy--;
                        break;
                case 2:
                        newy++;
                        break;
                case 3:
                        newx--;
                        break;
                case 4:
                        newx++;
                        break;
        }
        if(newx <= 0 || newx >= WIDTH || newy <= 0 || newy >= HEIGHT){
                return false;
        }
        snakenode *temp = snakehead;
        while(temp != NULL){
                if(temp->x == newx && temp->y == newy){
                        return false;
                }
                temp = temp->next;
        }
        snakenode *newhead = createnode(newx,newy);
        newhead->next = snakehead;
        snakehead = newhead;
        if(newx == food->x && newy == food->y){
                score += 10;
                createfood();
        }
        else{
                snakenode *delnode = snakehead;
                while(delnode->next->next != NULL){
                        delnode = delnode->next;
                }
                free(delnode->next);
                delnode->next = NULL;
        }
        return true;
}
int main(){
        initscr();
        cbreak();
        noecho();
        keypad(stdscr,TRUE);
        nodelay(stdscr,TRUE);
        srand((unsigned int)time(NULL));
        curs_set(0);
        initsnake();
        createfood();
        while(1){
                drawmap();
                keycontrol();
                if(!movesnake()){
                        clear();
                        mvprintw(HEIGHT/2,WIDTH/2,"game over");
                        refresh();
                        sleep(2);
                        break;
                }
                usleep(200000);
        }
        endwin();
        return 0;
}
