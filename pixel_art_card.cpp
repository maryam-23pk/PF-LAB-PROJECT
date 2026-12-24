// ============================================================
//  Pixel Art Gallery Card  (C++ + Raylib)
//  Artwork : "Midnight Cottage"  (24x24, 10 colors)
//  Student : MARYAM AMJAD | Roll No: 260201011 | Section: CS-07-B
// ============================================================
#include "raylib.h"
#include <string>
using namespace std;

// ---------- Constants ----------
const int ROWS = 24;
const int COLS = 24;
const int NUM_COLORS = 10;
const int CELL = 18;                 // size of one pixel-cell on screen

// ---------- Metadata stored in string variables ----------
string artTitle    = "MIDNIGHT COTTAGE";
string artTheme    = "Theme: Cozy Night Pixel Gallery (24x24 Color-by-Number)";
string studentName = "MARYAM AMJAD";
string rollNo      = "260201011";
string section     = "CS-07-B";
string cardLabel   = "Card #01";

// ---------- 1D string array: color names ----------
string colorNames[NUM_COLORS] = {
    "Night Sky",     // 0 (background)
    "Moon Cream",    // 1
    "Roof Red",      // 2
    "Wall Beige",    // 3
    "Window Gold",   // 4
    "Door Brown",    // 5
    "Grass Green",   // 6
    "Deep Hill",     // 7
    "Star White",    // 8
    "Smoke Gray"     // 9
};

// ---------- 2D integer array: the artwork (0 = background) ----------
int grid[ROWS][COLS] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,0,0,0,0,0,0,0,0},
    {0,0,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,8,0,0,0,0,0,0,1,1,1,1,0,0},
    {0,0,0,0,0,0,0,8,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,9,0,0,0,0,1,1,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,9,0,0,0,0,0,0,0,0},
    {0,0,0,8,0,0,0,0,0,0,0,0,0,0,9,0,0,0,8,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,0,0,0,0,0,0,8,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,2,2,2,2,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,2,2,2,2,2,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,2,2,2,2,2,2,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,2,2,2,2,2,2,2,2,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,3,3,3,3,3,3,3,3,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,3,4,4,3,3,4,4,3,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,3,4,4,3,3,4,4,3,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,3,3,3,5,5,3,3,3,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,3,3,3,5,5,3,3,3,0,0,0,0,0,0,0,0},
    {6,6,6,6,6,6,6,6,3,3,3,5,5,3,3,3,6,6,6,6,6,6,6,6},
    {6,6,6,6,6,6,6,6,6,6,6,3,3,6,6,6,6,6,6,6,6,6,6,6},
    {6,6,6,6,6,6,6,6,6,6,6,3,3,6,6,6,6,6,6,6,6,6,6,6},
    {7,7,7,7,7,7,7,7,7,7,7,3,3,7,7,7,7,7,7,7,7,7,7,7},
    {7,7,7,7,7,7,7,7,7,7,7,3,3,7,7,7,7,7,7,7,7,7,7,7},
    {7,7,7,7,7,7,7,7,7,7,7,3,3,7,7,7,7,7,7,7,7,7,7,7}
};

// ---------- switch-based color mapper ----------
Color getColor(int code)
{
    switch (code)
    {
        case 0:  return (Color){ 12,  18,  45, 255};   // Night Sky
        case 1:  return (Color){255, 244, 200, 255};   // Moon Cream
        case 2:  return (Color){200,  55,  60, 255};   // Roof Red
        case 3:  return (Color){222, 196, 150, 255};   // Wall Beige
        case 4:  return (Color){255, 200,  50, 255};   // Window Gold
        case 5:  return (Color){110,  65,  35, 255};   // Door Brown
        case 6:  return (Color){ 70, 170,  80, 255};   // Grass Green
        case 7:  return (Color){ 25,  95,  55, 255};   // Deep Hill
        case 8:  return (Color){245, 245, 255, 255};   // Star White
        case 9:  return (Color){150, 155, 165, 255};   // Smoke Gray
        default: return MAGENTA;                       // error color
    }
}

int main()
{
    const int W = 1000, H = 720;
    InitWindow(W, H, "Pixel Art Gallery Card - MARYAM AMJAD");
    SetTargetFPS(60);

    // ---------- Dynamic counting (scan the 2D array) ----------
    int counts[NUM_COLORS] = {0};
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            counts[grid[r][c]]++;

    int totalCells   = ROWS * COLS;
    int artworkPix   = totalCells - counts[0];     // everything except background
    int colorsUsed   = 0;
    for (int i = 0; i < NUM_COLORS; i++)
        if (counts[i] > 0) colorsUsed++;

    // ---------- Theme colors for the UI ----------
    Color bgWindow = {8, 12, 30, 255};
    Color boxFill  = {16, 24, 52, 255};
    Color border   = {90, 130, 200, 255};
    Color textMain = {230, 240, 255, 255};
    Color textAcc  = {110, 200, 255, 255};

    // ---------- Box rectangles (5-box layout) ----------
    Rectangle outer  = {10, 10, 980, 700};
    Rectangle header = {22, 22, 956, 70};
    Rectangle canvas = {22, 102, 540, 516};
    Rectangle legend = {572, 102, 406, 516};
    Rectangle footer = {22, 628, 956, 60};

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(bgWindow);

        // 1. Outer frame
        DrawRectangleLinesEx(outer, 3, border);

        // 2. Header box
        DrawRectangleRec(header, boxFill);
        DrawRectangleLinesEx(header, 2, border);
        DrawText(artTitle.c_str(), 40, 34, 32, textMain);
        DrawText(artTheme.c_str(), 40, 68, 16, textAcc);

        // 3. Pixel art canvas box
        DrawRectangleRec(canvas, boxFill);
        DrawRectangleLinesEx(canvas, 2, border);
        DrawText("24x24 PIXEL ART CANVAS", 40, 114, 16, textAcc);

        int gridW = COLS * CELL;
        int gx = (int)(canvas.x + (canvas.width - gridW) / 2);
        int gy = 142;

        for (int r = 0; r < ROWS; r++)
        {
            for (int c = 0; c < COLS; c++)
            {
                int x = gx + c * CELL;
                int y = gy + r * CELL;
                DrawRectangle(x, y, CELL, CELL, getColor(grid[r][c]));
                DrawRectangleLines(x, y, CELL, CELL, (Color){40, 55, 95, 255}); // cell border
            }
        }
        DrawRectangleLines(gx, gy, gridW, ROWS * CELL, border);

        // 4. Color legend & stats box
        DrawRectangleRec(legend, boxFill);
        DrawRectangleLinesEx(legend, 2, border);
        DrawText("COLOR LEGEND", 592, 114, 18, textMain);

        for (int i = 0; i < NUM_COLORS; i++)
        {
            int y = 150 + i * 36;
            DrawRectangle(592, y, 24, 24, getColor(i));
            DrawRectangleLines(592, y, 24, 24, WHITE);

            string label = to_string(i) + " - " + colorNames[i];
            DrawText(label.c_str(), 630, y + 3, 18, textMain);

            string px = to_string(counts[i]) + " px";
            int tw = MeasureText(px.c_str(), 18);
            DrawText(px.c_str(), 960 - tw, y + 3, 18, textAcc);
        }

        DrawLine(592, 520, 958, 520, border);
        string s1 = "Total Grid Cells: " + to_string(totalCells);
        string s2 = "Artwork Pixels (1-9): " + to_string(artworkPix);
        string s3 = "Colors Used: " + to_string(colorsUsed) + " (Codes 0-9)";
        DrawText(s1.c_str(), 592, 532, 17, textMain);
        DrawText(s2.c_str(), 592, 556, 17, textMain);
        DrawText(s3.c_str(), 592, 580, 17, textMain);

        // 5. Footer box
        DrawRectangleRec(footer, boxFill);
        DrawRectangleLinesEx(footer, 2, border);
        string info = "Student: " + studentName + "  |  Roll No: " + rollNo +
                      "  |  Section: " + section;
        DrawText(info.c_str(), 40, 649, 18, textMain);
        int cw = MeasureText(cardLabel.c_str(), 18);
        DrawText(cardLabel.c_str(), 960 - cw, 649, 18, textAcc);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
