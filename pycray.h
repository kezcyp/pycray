/* Define some colors */ 
#define BLACK_OVERLAY    CLITERAL(Color){   0,   0,   0, 200 } 
#define SELECTION        CLITERAL(Color){ 100, 200, 255, 64 } 

typedef struct RectangleTri {
    float x;
    float y;
    float width; 
    float height;
} RectangleTri;

void DrawRectangleTri(int posX, int posY, int width, int height, Color color1, Color color2);
void DrawRectangleTriV(Vector2 position, Vector2 size, Color color1, Color color2);
void DrawRectangleTriRec(RectangleTri rec, Color color1, Color color2);

/* check if vector2 is overlapping a rectangle*/
bool IsVector2OverlappingRectangle(Vector2 rect1, Rectangle rect2) {
    if (rect1.x >= rect2.x and rect1.x <= rect2.x + rect2.width and 
        rect1.y >= rect2.y and rect1.y <= rect2.y + rect2.height) {
        return true;
    }
    else {
        return false;
    }
};


