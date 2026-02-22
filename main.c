#include<stdio.h>
#include<raylib.h>
#include<raymath.h>



const Color BGCOLOR = BLACK;//{49, 47, 47,255};
const Color GRIDCOLOR = {70, 70, 70,255};

const int ScreenWidth = 1000;
const int ScreenHeight = 1000;
const int fps = 60;

const int cellsize = 20;
const int cellCount = ScreenHeight/cellsize;

float threshold = 0.5;

//you can add more colors if you like in here
Color Palette[10] = {RED,ORANGE,YELLOW,GREEN,BLUE,PURPLE,VIOLET,BROWN,BLACK,WHITE};

//cell structure
struct Cell
{
    int x;
    int y;
    Color color;
};

struct Cell cells[cellCount][cellCount];

int currentColor = 0;


//function Templates
int initCells(struct Cell cells[][cellCount], Color color, int cellCount);
int DrawCells(struct Cell cells[][cellCount], int cellCount);
void MouseColoring(Color color,struct Cell cells[][cellCount]);
int DrawGrid(Color color);

void blurPixels(struct Cell cells[][cellCount]);
Color averageColor(struct Cell cells[][cellCount], int x, int y, float decay);



//main function
int main(){
    
    InitWindow(ScreenWidth,ScreenHeight,"GLOWPAINT");
    SetTargetFPS(fps);
    initCells(cells,BGCOLOR,cellCount);
    
    //main loop
    while (WindowShouldClose() != true)
    {
        BeginDrawing();
        ClearBackground(BGCOLOR);
        DrawCells(cells,cellCount);
        //DrawGrid(GRIDCOLOR);
        DrawRectangle(ScreenWidth/25-5,ScreenHeight/25-5,ScreenHeight/25+10,ScreenHeight/25+10,DARKGRAY);
        DrawRectangle(ScreenWidth/25,ScreenHeight/25,ScreenHeight/25,ScreenHeight/25,Palette[currentColor]);
        MouseColoring(Palette[currentColor],cells);
        blurPixels(cells);
        EndDrawing();
    }
    return 0;
}

//add all cells into the cells array with their position and color  
int initCells(struct Cell Cells[][cellCount],Color color,int cellCount){

    for(int y=0;y<cellCount;y++){
    
        for(int x=0;x<cellCount;x++){

            struct Cell cell = {x,y,color};
            Cells[y][x].x =  x;
            Cells[y][x].y =  y;
            Cells[y][x].color = color;
        }

    }

    return 0;

}
//draws a grid 
int DrawGrid(Color color){
for(int y=0;y<cellCount;y++){
DrawLine(0,y*cellsize,ScreenWidth,y*cellsize,color);
}
for(int x = 0; x<cellCount; x++){
DrawLine(x*cellsize,0,x*cellsize,ScreenHeight,color);
}
return 0;
}

//To draw a single cell
int DrawCell(struct Cell cell){
    DrawRectangle(cellsize*cell.x,cellsize*cell.y,cellsize,cellsize,cell.color);
    return 0;
}

//gives average of colors of its neighbours and itself
Color averageColor(struct Cell cells[][cellCount],int x,int y,float decay){
    
    Color color = {
        (cells[y][x].color.r + cells[y][x-1].color.r +cells[y+1][x].color.r + cells[y][x+1].color.r+cells[y-1][x].color.r)/5 * decay ,
        (cells[y][x].color.g + cells[y][x-1].color.g +cells[y+1][x].color.g + cells[y][x+1].color.g+cells[y-1][x].color.g)/5 * decay,
        (cells[y][x].color.b + cells[y][x-1].color.b +cells[y+1][x].color.b + cells[y][x+1].color.b+cells[y-1][x].color.b)/5 * decay ,
        255
    };
    return color;
}

//make it glow
void blurPixels(struct Cell cells[][cellCount]){


    Color colorMat[cellCount][cellCount];
    for(int y=0;y<cellCount;y++){
    for(int x=0;x<cellCount;x++){
    if(x>-1 && y>0 && x<cellCount-1 && y<cellCount-1){
    Color cellcolor = cells[y][x].color;
    Color average = averageColor(cells,x,y,1);
    
    
    //to limit the spread 
    if(abs(average.r+average.g+average.b)-abs(cellcolor.r+cellcolor.g+cellcolor.b) < threshold)
    colorMat[y][x] = cellcolor;
    
    else colorMat[y][x] = average;

    }

    else{
        colorMat[y][x] = BGCOLOR;
    }
    }
    }
    for(int y=0;y<cellCount;y++)for(int x=0;x<cellCount;x++)cells[y][x].color = colorMat[y][x];
}

int DrawCells(struct Cell cells[][cellCount],int cellCount){
   
    for(int y=0;y<cellCount;y++){
    for(int x=0;x<cellCount;x++){

        DrawCell(cells[y][x]);
        
    }
    }
    return 0;
}

//painting logic
void MouseColoring(Color color,struct Cell cells[][cellCount]){
    Vector2 mpos = GetMousePosition();
    float wheel = GetMouseWheelMove();
    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
        int x = mpos.x/cellsize;
        int y = mpos.y/cellsize;
        if(x >= 0 && x < cellCount && y >= 0 && y < cellCount) cells[y][x].color = color;
    }
    if(wheel != 0){
        int psize = sizeof(Palette)/sizeof(Palette[0]);
        if((0 <= currentColor) || currentColor <= psize){
            currentColor += (int)wheel;
        }
        if(currentColor > psize || currentColor < 0){
            currentColor = 0;
        }
    }
}
