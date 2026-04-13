#include "raylib.h"
#include <math.h>
#include <stdlib.h>





typedef struct Circle {
    float radius;
    float angle;
    float speed;
    float length;
    Color color;
    struct Circle* next;
} Circle;

bool superfunmode = false;
float timer = 0.0f;

void add_balls(Circle* head) {
    Circle* current = head;


    while (current->next != NULL) {
        current = current->next;

        
    }

    Circle* newNode = (Circle*)malloc(sizeof(Circle));
    
    newNode->radius = (float)GetRandomValue(10, 25);
    
    newNode->length = (float)GetRandomValue(70, 130);
    
    newNode->angle = 0.0f;
    
    int speedVal = GetRandomValue(1, 10);
    int sign = GetRandomValue(0, 1) == 0 ? 1 : -1;
    newNode->speed = (float)(speedVal * sign) / 100.0f;
    

    newNode->color = (Color){ 
        (unsigned char)GetRandomValue(50, 255), 
        (unsigned char)GetRandomValue(50, 255), 
        (unsigned char)GetRandomValue(50, 255), 
        255 
    };
    
    newNode->next = NULL;

    current->next = newNode;
}

void randomizeColors(Circle* head) {
    Circle* current = head;
    while (current != NULL) {
        current->color = (Color){ 
            (unsigned char)GetRandomValue(50, 255), 
            (unsigned char)GetRandomValue(50, 255), 
            (unsigned char)GetRandomValue(50, 255), 
            255 
        };
        current = current->next;
    }
}

void remove_balls(Circle* head) {

    if (head == NULL || head->next == NULL) {
        return;
    }

    Circle* current = head;
    while (current->next->next != NULL) {
        current = current->next;
    }

    free(current->next);

    current->next = NULL;
}





int main() {


    InitWindow(1300, 900, "IEEE Exemption Task");
    SetTargetFPS(60);

    Circle* root = (Circle*)malloc(sizeof(Circle));
    root->radius = 20.0f;
    root->angle = 0.0f;
    root->speed = 0.0f;
    root->length = 0.0f;
    root->color = DARKGRAY;
    root->next = NULL; 
    bool exitbutton = true;

    while (!WindowShouldClose() && exitbutton) {
        if (IsKeyPressed(KEY_A)) add_balls(root);
        if (IsKeyPressed(KEY_R)) remove_balls(root);
        if (IsKeyPressed(KEY_C)) randomizeColors(root);
     if (IsKeyPressed(KEY_S)) superfunmode = !superfunmode;
     timer += GetFrameTime();
     if (IsKeyPressed(KEY_E)) exitbutton = false;

         BeginDrawing();

        ClearBackground(RAYWHITE);

        Vector2 currentPos = { 580.0f, 500.0f }; 
 
        Circle* current = root;

        while (current != NULL) {
            DrawCircleV(currentPos, current->radius, current->color);

            if (current->next != NULL) {
                current->next->angle += current->next->speed;
                Vector2 nextPos = {
                    currentPos.x + cosf(current->next->angle) * current->next->length,
                    currentPos.y + sinf(current->next->angle) * current->next->length
                };

                DrawLineEx(currentPos, nextPos, 3.0f, GRAY);
                currentPos = nextPos;
 }
        if (superfunmode) {
            float pulse = (sinf(timer * 5.0f) + 1.0f) / 2.0f; 
            current->color.a = (unsigned char)(pulse * 255);
        } else {
            current->color.a = 255;
        }
            current = current->next;
      }

        DrawText("Press 'A' to Add a Circle, 'R' to Remove a Circle, 'C' to Randomize Colors, 'S' to activate super fun mode, 'E' to Exit",  10, 10, 20, BLACK);
        EndDrawing();
}

    CloseWindow();

    return 0;
}
