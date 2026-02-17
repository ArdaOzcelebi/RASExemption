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

void AddCircle(Circle* head) {
    Circle* current = head;
    while (current->next != NULL) {
        current = current->next;
    }

    Circle* newNode = (Circle*)malloc(sizeof(Circle));
    newNode->radius = (float)GetRandomValue(10, 25);
    newNode->length = (float)GetRandomValue(70, 130);
    newNode->angle = 0.0f;
    newNode->speed = (float)GetRandomValue(-10, 10) / 100.0f;
    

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


void RemoveCircle(Circle* head) {

    if (head == NULL || head->next == NULL) {
        return;
    }

    Circle* current = head;    while (current->next->next != NULL) {
        current = current->next;
    }

    free(current->next);

    current->next = NULL;
}

int main() {
    InitWindow(800, 600, "IEEE Exemption Task");
    SetTargetFPS(60);

    Circle* root = (Circle*)malloc(sizeof(Circle));
    root->radius = 20.0f;
    root->color = DARKGRAY;
    root->next = NULL; 

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_A)) AddCircle(root);
        if (IsKeyPressed(KEY_R)) RemoveCircle(root);
        if (IsKeyPressed(KEY_C)) randomizeColors(root);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        Vector2 currentPos = { 400.0f, 300.0f }; 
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
            current = current->next;
        }

        DrawText("Press 'A' to Add a Circle, 'R' to Remove a Circle, 'C' to Randomize Colors", 10, 10, 20, BLACK);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}