#include <iostream>
#include <windows.h>
#include <stdio.h>
#include <GL/freeglut.h>
#include <math.h>
#define pi 3.142857
#include <cstdlib>
#include <ctime>
#include <vector>
#include <algorithm>
using namespace std;


bool isIntro=true;
int cloudPosx=0;
int rockX=0;
int playerY=0;
int sunX=1200;
int moonX=1200;
bool isJumping=false;
bool isSliding=false;
bool isSun=true;
int velocity=0;
int gravity=1;
int score = 0;
int level = 1;
bool isGameOver=false;


///for update game level///
bool isLevel1=true;
bool isLevel2=false;
bool manualLevel2=false;
const int LEVEL2_THRESHOLD=30;

bool isLevel3=false;
bool manualLevel3=false;
const int LEVEL3_THRESHOLD=230;

///obstacle for level 1///
vector<int> rockPositions;
const int MIN_ROCK_DISTANCE=200;
const int ROCK_SPEED = 5;
const int SCREEN_WIDTH = 1200;

///obstacle for level 2///
vector<int> flyingRockPositions;
const int MIN_FLYING_ROCK_DISTANCE=600;
const int FLYING_ROCK_SPEED =6 ;

///coin///
vector<int> coinPositions;
const int MIN_COIN_DISTANCE=100;
const int COIN_SPEED=ROCK_SPEED;

///obstacle for level 3///
vector<int> birdPositions;
const int MIN_BIRD_DISTANCE=900;
const int BIRD_SPEED=7;
///height of stone from ground///
int rockY=220;
float rotationAngle=0.0f;

///sounds///
void background_sound() {
    //PlaySound("background.wav", NULL, SND_ASYNC | SND_LOOP | SND_FILENAME);
    PlaySound("background.wav", NULL,SND_ASYNC|SND_FILENAME|SND_LOOP);

}

void slide_sound()
{
    PlaySound(NULL, NULL, 0);
    PlaySound("slide.wav", NULL, SND_ASYNC|SND_FILENAME|SND_NOSTOP);
}

void jump_sound()
{
    PlaySound(NULL, NULL, 0);
    PlaySound("jump.wav", NULL, SND_ASYNC|SND_FILENAME|SND_NOSTOP);
}

void roar_sound(){
    PlaySound(NULL, NULL, 0);
    PlaySound("roar.wav", NULL, SND_ASYNC|SND_FILENAME|SND_NOSTOP);
}

void coin_sound(){
    PlaySound(NULL, NULL, 0);
    PlaySound("coin_claim.wav", NULL, SND_ASYNC|SND_FILENAME|SND_NOSTOP);
}


void circle(GLfloat rx,GLfloat ry,GLfloat cx,GLfloat cy)///radius_x,radius_y,centre_position_x,centre_position_y///
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx,cy);
    for(int i=0; i<=360; i++)
    {
        float angle = 3.1416f * i/180;
        float x = rx * cosf(angle);
        float y = ry * sinf(angle);
        glVertex2f((x+cx),(y+cy));
    }
    glEnd();
}

void cloud(GLfloat x,GLfloat y,int r,int g,int b){
    glColor3ub(r,g,b);
    circle(30,30,x,y);

    glColor3ub(r,g,b);
    circle(30,30,x-30,y-20);

    glColor3ub(r,g,b);
    circle(30,30,x+30,y-20);
}

void sky(){
    glColor3ub(34, 38, 59);
    glBegin(GL_POLYGON);
    glVertex2i(0,0);
    glVertex2i(1200,0);
    glVertex2i(1200,800);
    glVertex2i(0,800);
    glEnd();
}

void stars(){
    glColor3ub(255,255,255);
    circle(1,1,10,300);
    glEnd();
    glColor3ub(255,255,255);
    circle(1,1,13,302);
    glEnd();
    glColor3ub(255,255,255);
    circle(1,1,10,504);
    glEnd();
    glColor3ub(255,255,255);
    circle(1,1,15,300);
    glEnd();
    glColor3ub(255,255,255);
    circle(1,1,20,215);
    glEnd();
    glColor3ub(255,255,255);
    circle(1,1,60,600);
    glEnd();
    glColor3ub(255,255,255);
    circle(1,1,65,700);
    glEnd();
    glColor3ub(255,255,255);
    circle(1,1,100,300);
    glEnd();
    glColor3ub(255,255,255);
    circle(1,1,150,500);
    glEnd();
    glColor3ub(255,255,255);
    circle(1,1,230,565);
    glEnd();
    glColor3ub(255,255,255);
    circle(1,1,300,600);
    glEnd();
    glColor3ub(255,255,255);
    circle(1,1,360,650);
    glEnd();
    glColor3ub(255,255,255);
    circle(1,1,600,300);
    glEnd();
    glColor3ub(255,255,255);
    circle(1,1,700,300);
    glEnd();
    glColor3ub(255,255,255);
    circle(1,1,900,450);
    glEnd();
    glColor3ub(255,255,255);
    circle(1,1,1000,300);
    glEnd();
    glColor3ub(255,255,255);
    circle(1,1,1000,400);
    glEnd();
    glColor3ub(255,255,255);
    circle(1,1,1100,560);
    glEnd();
    glColor3ub(255,255,255);
    circle(1,1,1150,400);
    glEnd();
}

void tree(GLfloat x,GLfloat y,int r1,int g1,int b1,int r2,int g2,int b2){
    glColor3ub(r1,g1,b1);
    glBegin(GL_TRIANGLES);
    glVertex2i(x,y);
    glVertex2i(x-10,y-20);
    glVertex2i(x+10,y-20);
    glEnd();
    glColor3ub(r1,g1,b1);
    glBegin(GL_TRIANGLES);
    glVertex2i(x,y-10);
    glVertex2i(x-20,y-40);
    glVertex2i(x+20,y-40);
    glEnd();
    glColor3ub(r1,g1,b1);
    glBegin(GL_TRIANGLES);
    glVertex2i(x,y-25);
    glVertex2i(x+30,y-65);
    glVertex2i(x-30,y-65);
    glEnd();
    glColor3ub(r2,g2,b2);
    glBegin(GL_POLYGON);
    glVertex2i(x-5,y-65);
    glVertex2i(x+5,y-65);
    glVertex2i(x+5,y-85);
    glVertex2i(x-5,y-85);
    glEnd();
}

void rock(GLfloat x){
    glColor3ub(128,128,128);
    glBegin(GL_POLYGON);
    glVertex2i(x+20,195);
    glVertex2i(x+50,195);
    glVertex2i(x+45,225);
    glVertex2i(x+30,220);
    glEnd();

    glColor3ub(96,96,96);
    glBegin(GL_POLYGON);
    glVertex2i(x+20,195);
    glVertex2i(x,195);
    glVertex2i(x+20,235);
    glVertex2i(x+30,220);
    glEnd();

    glColor3ub(160,160,160);
    glBegin(GL_POLYGON);
    glVertex2i(x+45,225);
    glVertex2i(x+30,220);
    glVertex2i(x+20,235);
    glVertex2i(x+35,238);
    glEnd();
}

void rock_in_lev_2(GLfloat x){
    glColor3ub(128,128,128);
    glBegin(GL_POLYGON);
    glVertex2i(x+20,195);
    glVertex2i(x+50,195);
    glVertex2i(x+45,225);
    glVertex2i(x+30,220);
    glEnd();

    glColor3ub(96,96,96);
    glBegin(GL_POLYGON);
    glVertex2i(x+20,195);
    glVertex2i(x,195);
    glVertex2i(x+20,235);
    glVertex2i(x+30,220);
    glEnd();

    glColor3ub(160,160,160);
    glBegin(GL_POLYGON);
    glVertex2i(x+45,225);
    glVertex2i(x+30,220);
    glVertex2i(x+20,235);
    glVertex2i(x+35,238);
    glEnd();
}


void rock_in_lev_3(GLfloat x){
    glColor3ub(128,128,128);
    glBegin(GL_POLYGON);
    glVertex2i(x+20,195);
    glVertex2i(x+50,195);
    glVertex2i(x+45,225);
    glVertex2i(x+30,220);
    glEnd();

    glColor3ub(96,96,96);
    glBegin(GL_POLYGON);
    glVertex2i(x+20,195);
    glVertex2i(x,195);
    glVertex2i(x+20,235);
    glVertex2i(x+30,220);
    glEnd();

    glColor3ub(160,160,160);
    glBegin(GL_POLYGON);
    glVertex2i(x+45,225);
    glVertex2i(x+30,220);
    glVertex2i(x+20,235);
    glVertex2i(x+35,238);
    glEnd();
}

void clouds(int r,int g,int b){
    ///cloud///
    cloud(100,550,r,g,b);
    cloud(250,500,r,g,b);
    cloud(430,520,r,g,b);
    cloud(680,580,r,g,b);
    cloud(820,450,r,g,b);
    cloud(900,530,r,g,b);
}

void ground_3rd_layer(int r1,int g1,int b1,int r2,int g2,int b2){
    ///soil///
    glColor3ub(r1,g1,b1);
    glBegin(GL_POLYGON);
    glVertex2i(1200,100);
    glVertex2i(0,100);
    glVertex2i(0,0);
    glVertex2i(1200,0);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(10,10,50,50);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(30,30,100,60);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(10,10,130,10);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(20,20,150,70);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(40,40,200,30);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(10,10,250,50);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(30,30,300,60);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(10,10,330,10);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(20,20,350,70);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(40,40,400,30);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(10,10,450,50);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(30,30,500,60);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(10,10,530,10);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(20,20,550,70);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(40,40,600,30);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(10,10,650,50);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(30,30,700,60);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(10,10,730,10);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(20,20,750,70);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(40,40,800,30);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(10,10,850,50);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(30,30,900,60);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(10,10,930,10);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(20,20,950,70);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(40,40,1000,30);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(10,10,1050,50);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(30,30,1100,60);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(10,10,1130,10);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(20,20,1150,70);
    glEnd();

    glColor3ub(r2,g2,b2);
    circle(40,40,1200,30);
    glEnd();
}

void mountain(int r1,int g1,int b1,int r2,int g2,int b2,int r3,int g3,int b3,int r4,int g4,int b4){
    ///middle mountain///
    glColor3ub(r1,g1,b1);
    glBegin(GL_TRIANGLES);
    glVertex2i(600,500);
    glVertex2i(800,195);
    glVertex2i(600,195);
    glEnd();

    glColor3ub(r2,g2,b2);
    glBegin(GL_TRIANGLES);
    glVertex2i(600,500);
    glVertex2i(400,195);
    glVertex2i(600,195);
    glEnd();

    ///ice///
    glColor3ub(r3,g3,b3);
    glBegin(GL_POLYGON);
    glVertex2i(600,500);
    glVertex2i(600,390);
    glVertex2i(580,420);
    glVertex2i(533,400);
    glEnd();

    glColor3ub(r4,g4,b4);
    glBegin(GL_POLYGON);
    glVertex2i(600,500);
    glVertex2i(600,390);
    glVertex2i(640,410);
    glVertex2i(667,400);
    glEnd();

    ///right mountain///
    glColor3ub(r1,g1,b1);
    glBegin(GL_TRIANGLES);
    glVertex2i(600,195);
    glVertex2i(300,450);
    glVertex2i(300,195);
    glEnd();

    glColor3ub(r2,g2,b2);
    glBegin(GL_TRIANGLES);
    glVertex2i(300,450);
    glVertex2i(300,195);
    glVertex2i(0,195);
    glEnd();

    ///ice///
    glColor3ub(r3,g3,b3);
    glBegin(GL_POLYGON);
    glVertex2i(300,450);
    glVertex2i(300,400);
    glVertex2i(280,415);
    glVertex2i(218,380);
    glEnd();

    glColor3ub(r4,g4,b4);
    glBegin(GL_POLYGON);
    glVertex2i(300,450);
    glVertex2i(300,400);
    glVertex2i(330,410);
    glVertex2i(382,380);
    glEnd();

    ///left mountain///

    glColor3ub(r1,g1,b1);
    glBegin(GL_TRIANGLES);
    glVertex2i(1000,400);
    glVertex2i(1000,195);
    glVertex2i(1300,195);
    glEnd();

    glColor3ub(r2,g2,b2);
    glBegin(GL_TRIANGLES);
    glVertex2i(700,195);
    glVertex2i(1000,400);
    glVertex2i(1000,195);
    glEnd();

    ///ice///
    glColor3ub(r3,g3,b3);
    glBegin(GL_POLYGON);
    glVertex2i(1000,400);
    glVertex2i(1000,350);
    glVertex2i(980,370);
    glVertex2i(881,320);
    glEnd();

    glColor3ub(r4,g4,b4);
    glBegin(GL_POLYGON);
    glVertex2i(1000,400);
    glVertex2i(1000,350);
    glVertex2i(1020,375);
    glVertex2i(1119,320);
    glEnd();
}

void hill(int r1,int g1,int b1,int r2,int g2,int b2){
    ///middle hill//
    glColor3ub(r1,g1,b1);
    circle(400,150,700,180);
    glEnd();
    ///left hill///
    glColor3ub(r2,g2,b2);
    circle(350,170,300,180);
    glEnd();
    ///right hill///
    glColor3ub(r2,g2,b2);
    circle(200,150,1100,170);
    glEnd();
}

void bird(int x) {
    // Bird body
    glColor3ub(139, 69, 19); // Brown
    circle(18, 8, x, 295);

    // Bird head
    glColor3ub(139, 69, 19);
    circle(8, 8, x + 18, 297);

    // Bird beak
    glColor3ub(255, 165, 0); // Orange
    glBegin(GL_TRIANGLES);
        glVertex2i(x + 24, 297);
        glVertex2i(x + 30, 294);
        glVertex2i(x + 30, 300);
    glEnd();

    // Bird wing
    glColor3ub(160, 82, 45); // Darker brown
    glBegin(GL_TRIANGLES);
        glVertex2i(x - 5, 295);
        glVertex2i(x - 10, 290);
        glVertex2i(x-2, 293);
    glEnd();
}
void coin(int x){
    glColor3ub(255,255,0);
    circle(20,20,x,225);
    glEnd();

    glColor3ub(204,204,0);
    circle(15,15,x,225);
    glEnd();
}

void stone(int posX) {
    glPushMatrix();
    glTranslatef((float)posX, (float)rockY, 0); // move to X, fixed Y
    glRotatef(rotationAngle, 0, 0, 1);         // rotate around Z-axis

    // Rock body
    glColor3ub(96, 96, 96); // Dark gray
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i += 15) {
        float angle = i * 3.1416f / 180.0f;
        float r = 25 + (rand() % 6 - 3); // irregular bumps
        float x = r * cosf(angle);
        float y = r * sinf(angle);
        glVertex2f(x, y);
    }
    glEnd();

    // Craters
    glColor3ub(80, 80, 80);
    circle(4, 4, -5, 5);
    circle(3, 3, 7, -3);
    circle(5, 5, 2, -8);

    // Highlight facet
    glColor3ub(140, 140, 140);
    circle(25 / 4, 25 / 4, 0, 25 / 2);

    glPopMatrix();
}

void idle() {
    rotationAngle += 0.1f;
    if (rotationAngle > 360) rotationAngle -= 360;

    glutPostRedisplay();
}


bool checkCollision(int player_left,int player_right,int player_bottom,int player_top,int object_left,int object_right,int object_bottom,int object_top) {
    return !(player_right < object_left || player_left > object_right || player_top < object_bottom || player_bottom > object_top);
}


void initBirds() {
    birdPositions.clear();
    srand(time(NULL));

    ///Start with some birds off-screen to the right///
    int currentPos=SCREEN_WIDTH+100;

    for (int i=0;i<5;i++) {
        birdPositions.push_back(currentPos);
        currentPos+=MIN_BIRD_DISTANCE+(rand()%100);
    }
}

///Function to update bird positions///
void updateBirds() {
    ///Move all birds to the left///
    for(int i=0;i<birdPositions.size();i++) {
        birdPositions[i]-=BIRD_SPEED;
    }

    ///Remove bird that are off-screen///
    /*birdPositions.erase(
        remove_if(birdPositions.begin(),birdPositions.end(),
            [](int pos){ return pos<-100; }),
        birdPositions.end()
    );*/

    ///Add new bird if the last one is far enough///
    if (birdPositions.empty()||birdPositions.back()<SCREEN_WIDTH-100){
        int lastPos=birdPositions.empty()?SCREEN_WIDTH:birdPositions.back();
        int newPos=lastPos + MIN_BIRD_DISTANCE+(rand()%100);
        birdPositions.push_back(newPos);
    }
}

/// Function to draw all level 3 obstacle///
void drawBirds() {
    for(int pos:birdPositions){
        bird(pos);
        stone(pos+300);
        rock_in_lev_3(pos+600);
    }
}

void birds(){
    drawBirds();
}

void initCoins() {
    coinPositions.clear();
    srand(time(NULL));

    ///Start with some coins off-screen to the right///
    int currentPos=SCREEN_WIDTH+100;

    for (int i=0;i<5;i++) {
        coinPositions.push_back(currentPos);
        currentPos+=MIN_COIN_DISTANCE+(rand()%100);
    }
}

///Function to update coin positions///
void updateCoins() {
    ///Move all coins to the left///
    for(int i=0;i<coinPositions.size();i++) {
        coinPositions[i]-=COIN_SPEED;
    }

    ///Remove coins that are off-screen///
    coinPositions.erase(
        remove_if(coinPositions.begin(),coinPositions.end(),
            [](int pos){ return pos<-100; }),
        coinPositions.end()
    );

    ///Add new coin if the last one is far enough///
    if (coinPositions.empty()||coinPositions.back()<SCREEN_WIDTH-100){
        int lastPos=coinPositions.empty()?SCREEN_WIDTH:coinPositions.back();
        int newPos=lastPos + MIN_COIN_DISTANCE+(rand()%100);
        coinPositions.push_back(newPos);
    }
}

/// Function to draw all coins///
void drawCoins() {
    for(int pos:coinPositions){
        coin(pos);
    }
}

void coins(){
    drawCoins();
}

void flying_obstacle(int x){
    glColor3ub(128,128,128);
    circle(10,10,x,295);
    glEnd();
}


void init_flying_rocks() {
    flyingRockPositions.clear();
    srand(time(NULL));

    ///Start with some flying rocks off-screen to the right///
    int currentPos=SCREEN_WIDTH+100;

    for (int i=0;i<5;i++) {
        flyingRockPositions.push_back(currentPos);
        currentPos+=MIN_FLYING_ROCK_DISTANCE+(rand()%100);
    }
}

///Function to update flying rock positions///
void update_flying_rocks() {
    ///Move all rocks to the left///
    for(int i=0;i<flyingRockPositions.size();i++) {
        flyingRockPositions[i]-=FLYING_ROCK_SPEED;
    }

    ///Remove flying rocks that are off-screen///
    /*flyingRockPositions.erase(
        remove_if(flyingRockPositions.begin(),flyingRockPositions.end(),
            [](int pos){ return pos<-100; }),
        flyingRockPositions.end()
    );*/

    ///Add new flying rock if the last one is far enough///
    if (flyingRockPositions.empty()||flyingRockPositions.back()<SCREEN_WIDTH-100){
        int lastPos=flyingRockPositions.empty()?SCREEN_WIDTH:flyingRockPositions.back();
        int newPos=lastPos + MIN_FLYING_ROCK_DISTANCE+(rand()%100);
        flyingRockPositions.push_back(newPos);
    }
}

/// Function to draw level 2 obstacles///
void draw_flying_rocks() {
    for(int pos:flyingRockPositions){
        flying_obstacle(pos);
        rock_in_lev_2(pos+300);
    }
}

void flying_obstacles(){
    draw_flying_rocks();
}


void initRocks() {
    rockPositions.clear();
    srand(time(NULL));

    ///Start with some rocks off-screen to the right///
    int currentPos=SCREEN_WIDTH+100;

    for (int i=0;i<5;i++) {
        rockPositions.push_back(currentPos);
        currentPos+=MIN_ROCK_DISTANCE+(rand()%100);
    }
}

///Function to update rock positions///
void updateRocks() {
    ///Move all rocks to the left///
    for(int i=0;i<rockPositions.size();i++) {
        rockPositions[i]-=ROCK_SPEED;
    }

    ///Remove rocks that are off-screen///
    rockPositions.erase(
        remove_if(rockPositions.begin(),rockPositions.end(),
            [](int pos){ return pos<-100; }),
        rockPositions.end()
    );

    ///Add new rock if the last one is far enough///
    if (rockPositions.empty()||rockPositions.back()<SCREEN_WIDTH-100){
        int lastPos=rockPositions.empty()?SCREEN_WIDTH:rockPositions.back();
        int newPos=lastPos + MIN_ROCK_DISTANCE+(rand()%100);
        rockPositions.push_back(newPos);
    }
}

/// Function to draw all level 1 obstacles///
void drawRocks() {
    for(int pos:rockPositions){
        rock(pos);
    }
}

void rocks(){
    drawRocks();
}

/// update obstacles by the basis of level ///
void obstacle_update(int value){
    if(!isIntro){
        updateCoins();

        if(isLevel1){
            updateRocks();
        }
        if(isLevel2){
            update_flying_rocks();
        }
        if(isLevel3){
            updateBirds();
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16,obstacle_update,0);
}

///checking collision between player, obstacle and coins///
void checkAllCollisions(){
    int playerLeft=86;
    int playerRight=130;
    int playerBottom=195+playerY;
    int playerTop=300+playerY;
    ///player box///
    if(isLevel1){
        /// Check collisions with rocks///
        for(int rockX:rockPositions){
            ///rock box///
            int rockLeft=rockX;
            int rockRight=rockX+50;
            int rockBottom=195;
            int rockTop=238;

            if(checkCollision(playerLeft,playerRight,playerBottom,playerTop,rockLeft,rockRight,rockBottom,rockTop)){
                roar_sound();
                cout<<"collision with rock"<<endl;
                isGameOver=true;
            }
        }
    }


    if(isLevel2){
        int currentPlayerLeft, currentPlayerRight, currentPlayerBottom, currentPlayerTop;

        if(isSliding){
            ///Sliding player has different collision box///
            currentPlayerLeft = 100;
            currentPlayerRight = 177;
            currentPlayerBottom = 195;
            currentPlayerTop = 258;
        } else {
            ///Normal standing/jumping player///
            currentPlayerLeft = playerLeft;
            currentPlayerRight = playerRight;
            currentPlayerBottom = playerBottom;
            currentPlayerTop = playerTop;
        }

        /// Check collisions with flying rocks///
        for(int flyingRockX:flyingRockPositions){
            ///rock box///
            int flyingRockLeft=flyingRockX;
            int flyingRockRight=flyingRockX+5;
            int flyingRockBottom=290;
            int flyingRockTop=300;

            if(checkCollision(currentPlayerLeft,currentPlayerRight,currentPlayerBottom,currentPlayerTop,flyingRockLeft,flyingRockRight,flyingRockBottom,flyingRockTop)){
                roar_sound();
                cout<<"collision with flying rock rock"<<endl;
                isGameOver=true;
            }
            ///boundary box for ground_rocks_in_level2///
            int groundRockX=flyingRockX+300;
            int groundRockLeft=groundRockX;
            int groundRockRight=groundRockX+50;
            int groundRockBottom=195;
            int groundRockTop=238;
            if(checkCollision(currentPlayerLeft,currentPlayerRight,currentPlayerBottom,currentPlayerTop,groundRockLeft,groundRockRight,groundRockBottom,groundRockTop)){
                roar_sound();
                cout<<"collision with level 2 ground rock"<<endl;
                isGameOver=true;
            }
        }
    }

    if(isLevel3){
        int currentPlayerLeft, currentPlayerRight, currentPlayerBottom, currentPlayerTop;

        if(isSliding){
            ///Sliding player has different collision box///
            currentPlayerLeft = 100;
            currentPlayerRight = 177;
            currentPlayerBottom = 195;
            currentPlayerTop = 258;
        } else{
            ///Normal standing/jumping player///
            currentPlayerLeft = playerLeft;
            currentPlayerRight = playerRight;
            currentPlayerBottom = playerBottom;
            currentPlayerTop = playerTop;
        }

        /// Check collisions with flying rocks///
        for(int birdX:birdPositions){
            ///bird box///
            int birdLeft=birdX-10;
            int birdRight=birdX+20;;
            int birdBottom=295;
            int birdTop=304;

            if(checkCollision(currentPlayerLeft,currentPlayerRight,currentPlayerBottom,currentPlayerTop,birdLeft,birdRight,birdBottom,birdTop)){
                roar_sound();
                cout<<"collision with bird"<<endl;
                isGameOver=true;
            }

            ///boundary box for rolling stone_in_level3///
            int groundStoneX=birdX+300;
            int groundStoneLeft=groundStoneX-25;
            int groundStoneRight=groundStoneX+25;
            int groundStoneBottom=195;
            int groundStoneTop=245;
            if(checkCollision(currentPlayerLeft,currentPlayerRight,currentPlayerBottom,currentPlayerTop,groundStoneLeft,groundStoneRight,groundStoneBottom,groundStoneTop)){
                roar_sound();
                cout<<"collision with level 3 ground stone"<<endl;
                isGameOver=true;
            }
            ///boundary box for rock_in_level3///
            int groundRockX=birdX+600;
            int groundRockLeft=groundRockX;
            int groundRockRight=groundRockX+50;
            int groundRockBottom=195;
            int groundRockTop=238;
            if(checkCollision(currentPlayerLeft,currentPlayerRight,currentPlayerBottom,currentPlayerTop,groundRockLeft,groundRockRight,groundRockBottom,groundRockTop)){
                roar_sound();
                cout<<"collision with level 3 ground rock"<<endl;
                isGameOver=true;
            }
        }
    }

    ///Check collisions with coins///
    for(auto it = coinPositions.begin(); it != coinPositions.end(); ){
        ///coin box///
        int coinLeft=*it - 20;
        int coinRight=*it + 20;
        int coinBottom=205;
        int coinTop=245;

        if(checkCollision(playerLeft,playerRight,playerBottom,playerTop,coinLeft,coinRight,coinBottom,coinTop)){
            //coin_sound();
            cout<<"collected coin"<<endl;
            score += 10;

            if (score>=LEVEL2_THRESHOLD&&!isLevel2&&isLevel1){
                isLevel1=false;
                isLevel2 = true;
                level = 2;
                cout << "Level 2 activated! Flying obstacles incoming!" << endl;
            }

            if (score>=LEVEL3_THRESHOLD&&isLevel2&&!isLevel1){
                //isLevel1=false;
                isLevel2 = false;
                isLevel3=true;
                level = 3;
                cout << "Level 3 activated! birds incoming!" << endl;
            }

            it = coinPositions.erase(it);
        } else {
            ++it;
        }
    }
}


void hill_trees(int r1,int g1,int b1,int r2,int g2,int b2){
    /// hill trees///
    tree(100,280,r1,g1,b1,r2,g2,b2);
    tree(250,280,r1,g1,b1,r2,g2,b2);
    tree(310,280,r1,g1,b1,r2,g2,b2);
    tree(350,280,r1,g1,b1,r2,g2,b2);
    tree(500,280,r1,g1,b1,r2,g2,b2);
    tree(530,280,r1,g1,b1,r2,g2,b2);
    tree(180,310,r1,g1,b1,r2,g2,b2);
    tree(240,380,r1,g1,b1,r2,g2,b2);
    tree(340,370,r1,g1,b1,r2,g2,b2);
    tree(420,320,r1,g1,b1,r2,g2,b2);
    tree(30,320,r1,g1,b1,r2,g2,b2);
    tree(600,280,r1,g1,b1,r2,g2,b2);
    tree(680,280,r1,g1,b1,r2,g2,b2);
    tree(720,280,r1,g1,b1,r2,g2,b2);
    tree(750,280,r1,g1,b1,r2,g2,b2);
    tree(800,280,r1,g1,b1,r2,g2,b2);
    tree(830,280,r1,g1,b1,r2,g2,b2);
    tree(870,280,r1,g1,b1,r2,g2,b2);
    tree(920,280,r1,g1,b1,r2,g2,b2);
    tree(1020,280,r1,g1,b1,r2,g2,b2);
    tree(1100,280,r1,g1,b1,r2,g2,b2);
    tree(1190,280,r1,g1,b1,r2,g2,b2);
    tree(970,340,r1,g1,b1,r2,g2,b2);
    tree(1070,360,r1,g1,b1,r2,g2,b2);
}

void player(){
    ///human shape///
    glPushMatrix();
    glTranslated(0,playerY,0);
    ///hair///
    glColor3ub(0,0,0);
    circle(10,12,100,294);
    glEnd();
    ///face///
    glColor3ub(255,229,204);
    glPointSize(4.0);
    glBegin(GL_POLYGON);
    glVertex2i(110, 294);
    glVertex2i(100,294);
    glVertex2i(100,282);
    glVertex2i(110,281);
    glEnd();
    ///eye///
    glColor3ub(0,0,0);
    circle(1,1,105,290);
    glEnd();
    ///neck///
    glColor3ub(255,204,253);
    glPointSize(4.0);
    glBegin(GL_POLYGON);
    glVertex2i(100,282);
    glVertex2i(108,281);
    glVertex2i(108,275);
    glVertex2i(100,275);
    glEnd();

    ///Right hand///
    glColor3ub(255,229,204);
    glPointSize(4.0);
    glBegin(GL_POLYGON);
    glVertex2i(96,270);
    glVertex2i(90,265);
    glVertex2i(90,250);
    glVertex2i(94,250);
    glVertex2i(94,260);
    glVertex2i(96,262);
    glEnd();
    ///right hand finger///
    ///thumb///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(92,250);
    glVertex2i(96,245);
    glEnd();
    ///index finger///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(92,250);
    glVertex2i(95,242);
    glEnd();
    ///middle finger///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(92,250);
    glVertex2i(92,242);
    glEnd();
    ///ring finger///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(92,250);
    glVertex2i(89,242);
    glEnd();
    ///pinky finger///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(92,250);
    glVertex2i(89,245);
    glEnd();
    ///right hand palm///
    glColor3ub(255,229,204);
    circle(2,2,92,248);
    ///left hand///
    glColor3ub(255,229,204);
    glPointSize(4.0);
    glBegin(GL_POLYGON);
    glVertex2i(108,260);
    glVertex2i(122,275);
    glVertex2i(122,268);
    glVertex2i(108,266);
    glEnd();
    ///left hand finger///
    ///thumb///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(122,271);
    glVertex2i(125,278);
    glEnd();
    ///index finger///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(122,271);
    glVertex2i(130,276);
    glEnd();
    ///middle finger///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(122,271);
    glVertex2i(130,271);
    glEnd();
    ///ring finger///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(122,271);
    glVertex2i(130,267);
    glEnd();
    ///pinky finger///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(122,271);
    glVertex2i(127,264);
    glEnd();
    ///left hand palm///
    glColor3ub(255,229,204);
    circle(2,2,124,271);
    ///right leg///
    glColor3ub(0,0,255);
    glPointSize(4.0);
    glBegin(GL_POLYGON);
    glVertex2i(96,250);
    glVertex2i(112,250);
    glVertex2i(120,202);
    glVertex2i(115,200);
    glEnd();
    ///right shoe///
    glColor3ub(224,224,244);
    glPointSize(4.0);
    glBegin(GL_POLYGON);
    glVertex2i(120,202);
    glVertex2i(115,200);
    glVertex2i(115,195);
    glVertex2i(130,195);
    glEnd();
    ///left leg///

    glColor3ub(0,0,255);
    glPointSize(4.0);
    glBegin(GL_POLYGON);
    glVertex2i(96,250);
    glVertex2i(110,250);
    glVertex2i(91,200);
    glVertex2i(86,202);
    glEnd();

    ///right show///
    glColor3ub(224,224,244);
    glPointSize(4.0);
    glBegin(GL_POLYGON);
    glVertex2i(91,200);
    glVertex2i(86,202);
    glVertex2i(86,195);
    glVertex2i(101,195);
    glEnd();
    ///body///
    glColor3ub(255,0,0);
    glPointSize(4.0);
    glBegin(GL_POLYGON);
    glVertex2i(108,275);
    glVertex2i(100,275);
    glVertex2i(96,270);
    glVertex2i(96,247);
    glVertex2i(112,247);
    glVertex2i(112,270);
    glEnd();

    glPopMatrix();
}

void slide_player(){
    ///sliding human///
    ///hair///
    glColor3ub(0,0,0);
    circle(10,12,100,258);
    glEnd();
    ///face///
    glColor3ub(255,229,204);
    glPointSize(4.0);
    glBegin(GL_POLYGON);
    glVertex2i(110, 258);
    glVertex2i(100,258);
    glVertex2i(100,246);
    glVertex2i(110,245);
    glEnd();
    ///eye///
    glColor3ub(0,0,0);
    circle(1,1,105,255);
    glEnd();
    ///neck///
    glColor3ub(255,204,253);
    glPointSize(4.0);
    glBegin(GL_POLYGON);
    glVertex2i(100,246);
    glVertex2i(108,245);
    glVertex2i(108,239);
    glVertex2i(100,239);
    glEnd();
    ///Right hand///
    glColor3ub(255,229,204);
    glPointSize(4.0);
    glBegin(GL_POLYGON);
    glVertex2i(96,234);
    glVertex2i(90,229);
    glVertex2i(90,214);
    glVertex2i(94,214);
    glVertex2i(94,224);
    glVertex2i(96,226);
    glEnd();
    ///right hand finger///
    ///thumb///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(92,214);
    glVertex2i(96,209);
    glEnd();
    ///index finger///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(92,214);
    glVertex2i(95,206);
    glEnd();
    ///middle finger///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(92,214);
    glVertex2i(92,206);
    glEnd();
    ///ring finger///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(92,214);
    glVertex2i(89,206);
    glEnd();
    ///pinky finger///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(92,214);
    glVertex2i(89,209);
    glEnd();
    ///right hand palm///
    glColor3ub(255,229,204);
    circle(2,2,92,212);
    ///left hand///
    glColor3ub(255,229,204);
    glPointSize(4.0);
    glBegin(GL_POLYGON);
    glVertex2i(108,229);
    glVertex2i(122,244);//122,275
    glVertex2i(122,237);
    glVertex2i(108,235);
    glEnd();
    ///left hand finger///
    ///thumb///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(122,240);
    glVertex2i(125,247);
    glEnd();
    ///index finger///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(122,240);
    glVertex2i(130,245);
    glEnd();
    ///middle finger///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(122,240);
    glVertex2i(130,240);
    glEnd();
    ///ring finger///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(122,240);
    glVertex2i(130,236);
    glEnd();
    ///pinky finger///
    glColor3ub(255,229,204);
    glBegin(GL_LINES);
    glVertex2i(122,240);
    glVertex2i(127,233);
    glEnd();
    ///left hand palm///
    glColor3ub(255,229,204);
    circle(2,2,124,240);
    ///body///
    glColor3ub(255,0,0);
    glPointSize(4.0);
    glBegin(GL_POLYGON);
    glVertex2i(108,239);
    glVertex2i(100,239);
    glVertex2i(96,234);
    glVertex2i(96,211);
    glVertex2i(112,211);
    glVertex2i(112,234);
    glEnd();
    ///right leg///
    glColor3ub(0,0,255);
    glPointSize(4.0);
    glBegin(GL_POLYGON);
    glVertex2i(96,211);
    glVertex2i(112,211);
    glVertex2i(172,200);
    glVertex2i(172,195);
    glVertex2i(96,195);
    glEnd();
    ///bum///
    glColor3ub(0,0,255);
    circle(8,8,102,203);
    glEnd();
    ///right leg show///
    glColor3ub(224,224,244);
    glBegin(GL_POLYGON);
    glVertex2i(172,200);
    glVertex2i(172,195);
    glVertex2i(177,195);
    glVertex2i(175,210);
    glEnd();

    ///left leg///
    glColor3ub(0,0,255);
    glBegin(GL_TRIANGLES);
    glVertex2i(112,211);
    glVertex2i(137,220);
    glVertex2i(172,195);
    glEnd();
    ///line///
    glColor3ub(0,0,0);
    glBegin(GL_POLYGON);
    glVertex2i(112,211);
    glVertex2i(172,200);
    glVertex2i(175,199.5);
    glVertex2i(112,210.5);
    glEnd();
}

void slideTimer(int value) {
    isSliding = false;
}

void grass(int r1,int g1,int b1,int r2,int g2,int b2){
    ///first layer grass///
    glColor3ub(r1,g1,b1);
    glBegin(GL_POLYGON);
    glVertex2i(1200,195);
    glVertex2i(0,195);
    glVertex2i(0,165);
    glVertex2i(1200,165);
    glEnd();
    ///second layer grass//
    glColor3ub(r2,g2,b2);
    glBegin(GL_POLYGON);
    glVertex2i(0,165);
    glVertex2i(1200,165);
    glVertex2i(1200,100);
    glVertex2i(0,100);
    glEnd();
}

void sun(){
    glColor3ub(255,255,0);
    circle(40,40,1200,530);
    glEnd();
}

void moon(){
    glColor3ub(255,255,215);
    circle(40,40,1200,530);
    glEnd();
}

void update(int value){
    if(!isIntro && !isGameOver){
        cloudPosx-=1;
        if(cloudPosx<=0){
            cloudPosx=1200;
        }

        if(isJumping){
            playerY+=velocity;
            velocity-=gravity;

            if(playerY<=0){
            playerY=0;
            velocity=0;
            isJumping=false;
            }
        }
        checkAllCollisions();
    }
    glutPostRedisplay();
    glutTimerFunc(20,update,0);
}

void day_night_update(int value){
    if(!isIntro){
        if(isSun){
        sunX-=1;
        if(sunX<0){
            isSun=false;
            moonX=1200;
        }
        }else{
        moonX-=1;
            if(moonX<0){
            isSun=true;
            sunX=1200;
            }
        }
    }
    glutPostRedisplay();
    glutTimerFunc(20,day_night_update,0);
}


void keyboard(unsigned char key,int x,int y){

        if(isIntro){
            if(key==' '){
                isIntro=false;
                background_sound();
            }
            return;
        }
        if(!isGameOver){
        if(key=='j'){
            if(!isJumping){
                isJumping=true;
                velocity=15;
                //jump_sound();
            }
        }else if(key=='s'){
            if(!isSliding){
                isSliding=true;
                glutTimerFunc(600,slideTimer,0);
                //slide_sound();
            }
        }else if(key=='t'){
            isLevel1=false;
            isLevel2=true;
        }else if(key=='h'){
            isLevel2=false;
            isLevel3=true;
        }
        }else{
        if(key=='r') {
            cout<<"Game Restarted!"<<endl;
            isGameOver=false;
            score=0;
            playerY=0;
            isLevel1=true;
            isLevel2=false;
            isLevel3=false;
            isJumping=false;
            isSliding=false;
            level=1;
            velocity=0;
            rockPositions={400,800,1200};
            coinPositions={600,1000,1400};
            background_sound();
        }
    }
}

void day(){
    glPushMatrix();
    glTranslatef(cloudPosx,0,0);
    mountain(153,255,255,102,255,255,226, 226, 226,255,255,255);
    hill(0, 192, 128,128, 203, 0);
    clouds(255,255,255);
    hill_trees(0,102,51,102,51,0);
    ground_3rd_layer(153,76,0,102,51,0);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(cloudPosx-1200,0,0);
    mountain(153,255,255,102,255,255,226, 226, 226,255,255,255);
    hill(0, 192, 128,128, 203, 0);
    clouds(255,255,255);
    hill_trees(0,102,51,102,51,0);
    ground_3rd_layer(153,76,0,102,51,0);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(sunX,0,0);
    sun();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(sunX-1200,0,0);
    sun();
    glPopMatrix();

    coins();
    grass(153,255,51,102,204,51);
}

void night(){
    sky();
    glPushMatrix();
    glTranslatef(cloudPosx,0,0);
    stars();
    mountain(25, 52, 63,16, 40, 52,59,58,64,78,77,85);
    hill(62, 60, 68,34, 38, 41);
    clouds(62,60,68);
    hill_trees(34, 38, 37,34, 38, 38);
    ground_3rd_layer(35, 23, 11,33, 20, 10);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(cloudPosx-1200,0,0);
    stars();
    mountain(25, 52, 63,16, 40, 52,59,58,64,78,77,85);
    hill(62, 60, 68,34, 38, 41);
    clouds(62,60,68);
    hill_trees(34, 38, 37,34, 38, 38);
    ground_3rd_layer(35, 23, 11,33, 20, 10);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(moonX,0,0);
    moon();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(moonX-1200,0,0);
    moon();
    glPopMatrix();

    coins();
    grass(78, 87, 47,46, 54, 30);
}

void score_board(){
    glColor3ub(0,0,0);
    glBegin(GL_POLYGON);
    glVertex2i(0,600);
    glVertex2i(0,650);
    glVertex2i(1200,650);
    glVertex2i(1200,600);
    glEnd();
}

void renderBitmapString(int x, int y, int z, void *font, char *string)
{
    char *c;
    glRasterPos3f(x, y,z);
    for (c=string; *c != '\0'; c++){
        glutBitmapCharacter(font, *c);
    }
}

// Add this new function for the introduction page
void renderBitmapString2D(int x, int y, void *font, const char *string) {
    const char *c;
    glRasterPos2f(x, y);
    for (c = string; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
}

void drawIntroPage() {

    glClear(GL_COLOR_BUFFER_BIT);
    // Background gradient
    glBegin(GL_POLYGON);
    glColor3ub(34, 38, 59);  // Dark blue
    glVertex2i(0, 0);
    glVertex2i(1200, 0);
    glColor3ub(70, 130, 180);  // Steel blue
    glVertex2i(1200, 650);
    glVertex2i(0, 650);
    glEnd();

    // Title
    glColor3ub(255, 215, 0);  // Gold color
    renderBitmapString2D(450, 500, GLUT_BITMAP_TIMES_ROMAN_24, "MOUNTAIN RUNNER");

    // Instructions
    glColor3ub(255, 255, 255);  // White
    renderBitmapString2D(400, 400, GLUT_BITMAP_HELVETICA_18, "HOW TO PLAY:");
    renderBitmapString2D(400, 350, GLUT_BITMAP_HELVETICA_18, "Press 'J' to JUMP over obstacles");
    renderBitmapString2D(400, 320, GLUT_BITMAP_HELVETICA_18, "Press 'S' to SLIDE under obstacles");
    renderBitmapString2D(400, 290, GLUT_BITMAP_HELVETICA_18, "Collect coins to increase your score");
    renderBitmapString2D(400, 260, GLUT_BITMAP_HELVETICA_18, "Avoid rocks, flying rocks, and birds");

    // Level information
    renderBitmapString2D(400, 200, GLUT_BITMAP_HELVETICA_18, "LEVELS:");
    renderBitmapString2D(400, 170, GLUT_BITMAP_HELVETICA_18, "Level 1: Ground obstacles just coins and stationary rocks");
    renderBitmapString2D(400, 140, GLUT_BITMAP_HELVETICA_18, "Level 2: Flying rocks");
    renderBitmapString2D(400, 110, GLUT_BITMAP_HELVETICA_18, "Level 3: Birds as well as rolling rocks");

    // Start instruction
    glColor3ub(0, 255, 0);  // Green
    renderBitmapString2D(450, 50, GLUT_BITMAP_TIMES_ROMAN_24, "Press SPACE to Start");
    glFlush();

}


void myDisplay(void){
    if(isIntro){
        drawIntroPage();
        return;
    }
    glClear(GL_COLOR_BUFFER_BIT);

    char scoreStr[50];
    sprintf(scoreStr, "SCORE : %d", score);

    if(isGameOver) {
        renderBitmapString(550, 350, 0, GLUT_BITMAP_TIMES_ROMAN_24,"GAME OVER!");
        renderBitmapString(550, 300, 0, GLUT_BITMAP_TIMES_ROMAN_24,scoreStr);
        renderBitmapString(550, 250, 0, GLUT_BITMAP_TIMES_ROMAN_24,"Press 'R' to Restart");
    } else {
        if(isSun){
        day();
        }else{
            night();
        }

        if(isSliding){
            slide_player();
        }else{
            player();
        }

        if(isLevel1){
            rocks();
            char levelStr[50];
            sprintf(levelStr, "LEVEL : %d", level);
            renderBitmapString(650, 610, 0, GLUT_BITMAP_TIMES_ROMAN_24, levelStr);
        }else if(isLevel2){
            flying_obstacles();
            char levelStr[50];
            sprintf(levelStr, "LEVEL : %d", level);
            renderBitmapString(650, 610, 0, GLUT_BITMAP_TIMES_ROMAN_24, levelStr);
        }else if(isLevel3){
            birds();
            char levelStr[50];
            sprintf(levelStr, "LEVEL : %d", level);
            renderBitmapString(650, 610, 0, GLUT_BITMAP_TIMES_ROMAN_24, levelStr);
        }

        score_board();
        glColor3f(1.0,0.0,0.0);

        renderBitmapString(10, 610, 0, GLUT_BITMAP_TIMES_ROMAN_24, scoreStr);

        char levelStr[50];
        sprintf(levelStr, "LEVEL : %d", level);
        renderBitmapString(650, 610, 0, GLUT_BITMAP_TIMES_ROMAN_24, levelStr);
    }
    glFlush();
}

void myInit(void){
    glClearColor(0.8, 1.0, 1.0, 1.0);
    glColor3f(0.0,0.0,0.0);
    glPointSize(4.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,1200,0,650);
}

int main(int argc,char** argv){
    srand(time(NULL));
    initRocks();
    initCoins();
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_SINGLE|GLUT_RGB);
    glutInitWindowSize(1200,650);
    glutInitWindowPosition(50,50);
    glutCreateWindow("Mountain Runner");
    glutDisplayFunc(myDisplay);
    myInit();
    glutTimerFunc(0,update,0);
    glutTimerFunc(0,obstacle_update,0);
    glutTimerFunc(0,day_night_update,0);
    glutKeyboardFunc(keyboard);
    background_sound();
    glutMainLoop();
    return 0;
}
