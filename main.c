#include "raylib.h"
#include <stdio.h>
#include <math.h>

int screenWidth = 600;
int screenHeight = 600;

void drawVertex(Vector3 p) {
    int s = 1;
    DrawCircle((int)p.x, (int)p.y, s, WHITE);
}

void drawFace(Vector3 p, Vector3 p2, Vector3 p3) {
    Vector2 tri1;
    Vector2 tri2;
    Vector2 tri3;
    tri3.x = p.x;
    tri3.y = p.y;
    tri2.x = p2.x;
    tri2.y = p2.y;
    tri1.x = p3.x;
    tri1.y = p3.y;
    DrawLine(tri1.x, tri1.y, tri2.x, tri2.y, WHITE);
    DrawLine(tri2.x, tri2.y, tri3.x, tri3.y, WHITE);
    DrawLine(tri3.x, tri3.y, tri1.x, tri1.y, WHITE);
}

void project(Vector3 *p){
    p->x = p->x/(p->z/2);
    p->y = p->y/(p->z/2);
    p->x = (p->x + 1) / 2 * screenWidth;
    p->y = (1 - (p->y + 1) / 2) * screenHeight;
}

void rotate_xy(Vector3 *p, float angle, float centerX, float centerZ){
    float x = p->x - centerX;
    float z = p->z - centerZ;
    float c = cos(angle);
    float s = sin(angle);
    p->x = centerX + x*c - z*s;
    p->z = centerZ + x*s + z*c;
}

void rotate_xz(Vector3 *p, float angle2, float centerX, float centerZ){
    float x = p->x - centerX;
    float y = p->y - centerZ;
    float c = cos(angle2);
    float s = sin(angle2);
    p->x = centerX + x*c - y*s;
    p->y = centerZ + x*s + y*c;
}

void rotate_zy(Vector3 *p, float angle3, float centerX, float centerZ){
    float z = p->z - centerX;
    float y = p->y - centerZ;
    float c = cos(angle3);
    float s = sin(angle3);
    p->z = centerX + z*c + y*s;
    p->y = centerZ + -z*s + y*c;
}

int main(void) {
    InitWindow(screenWidth, screenHeight, "3D renderer");
    SetTargetFPS(60);

    FILE *pFile = fopen("monkey.obj", "r");

    Vector3 model[100200];
    Vector3 faces[100200];

    int count = 0;
    int faceCount = 0;

    char line[256];

    while (fgets(line, sizeof(line), pFile)) {
        if (line[0] == 'v' && line[1] == ' ') {
            if (count < 100200) {
                sscanf(line + 2, "%f %f %f",
                       &model[count].x,
                       &model[count].y,
                       &model[count].z);
                count++;
            }
        }

        if (line[0] == 'f' && line[1] == ' ') {
            if (faceCount < 100200) {
                sscanf(line + 2, "%f/%*f/%*f %f/%*f/%*f %f/%*f/%*f",
                       &faces[faceCount].x,
                       &faces[faceCount].y,
                       &faces[faceCount].z);
                faceCount++;
            }
        }
    }

    float angle = 0;
    float angle2 = 0;
    float angle3 = 0;

    while (!WindowShouldClose()) {
        if (IsKeyDown(KEY_W)){
            for (int i = 0; i < count; i++){
              model[i].z -= 0.025;  
            }
        } else if (IsKeyDown(KEY_S)){
            for (int i = 0; i < count; i++){
              model[i].z += 0.025;  
            }
        } else if (IsKeyDown(KEY_D)){
            for (int i = 0; i < count; i++){
              model[i].x -= 0.025;  
            }
        } else if (IsKeyDown(KEY_A)){
            for (int i = 0; i < count; i++){
              model[i].x += 0.025;  
            }
        } else if(IsKeyDown(KEY_LEFT_SHIFT)){
            for (int i = 0; i < count; i++){
              model[i].y += 0.025;  
            }
        } else if(IsKeyDown(KEY_SPACE)){
            for (int i = 0; i < count; i++){
              model[i].y -= 0.025;  
            }
        }
        
        if (IsKeyDown(KEY_LEFT)){
            angle -= 0.030;
        } else if (IsKeyDown(KEY_RIGHT)){
            angle += 0.030;
        } else if (IsKeyDown(KEY_COMMA)){
            angle2 += 0.030;
        } else if (IsKeyDown(KEY_PERIOD)){
            angle2 -= 0.030;
        } else if (IsKeyDown(KEY_UP)){
            angle3 += 0.030;
        } else if (IsKeyDown(KEY_DOWN)){
            angle3 -= 0.030;
        }
        float centerX = 0;
        float centerZ = 0;


        Vector3 vertexScreenPos[count] = {};
        for (int i = 0; i <count; i++){
            vertexScreenPos[i] = model[i];  
            rotate_xy(&vertexScreenPos[i], angle, centerX, centerZ);
            rotate_xz(&vertexScreenPos[i], angle2, centerX, centerZ);
            rotate_zy(&vertexScreenPos[i], angle3, centerX, centerZ);
            project(&vertexScreenPos[i]);
        }
 
        BeginDrawing();
        ClearBackground(BLACK);

        for (int i = 0; i < faceCount; i++){
            int vertex1 = faces[i].x - 1;
            int vertex2 = faces[i].y - 1;
            int vertex3 = faces[i].z - 1;
            if (vertexScreenPos[vertex3].z > 0){
                drawFace(vertexScreenPos[vertex1], vertexScreenPos[vertex2], vertexScreenPos[vertex3]);
            } 
        }

        // for (int i = 0; i < count; i++){
        //     drawVertex(vertexScreenPos[i]);
        // }
        EndDrawing();
    }

    fclose(pFile);
    CloseWindow();
    return 0;
}
