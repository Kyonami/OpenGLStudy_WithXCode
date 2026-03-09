#define GL_SILENCE_DEPRECATION

#include <iostream>
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#include <math.h>

using namespace std;

float CamAzimuth = 0;
float CamElevation = 0;
float CamDistance = 3;
float CubeRotation = 0;
float CubeX = 0;    // -1 ~ 1
float CubeScale = 1;

#define Deg2Rad (M_PI / 180)

float GetXPos()
{
    return CamDistance * cos(CamElevation * Deg2Rad) * cos(CamAzimuth * Deg2Rad);
}
float GetYPos()
{
    return CamDistance * sin(CamElevation * Deg2Rad);
}
float GetZPos()
{
    return CamDistance * cos(CamElevation * Deg2Rad) * sin(CamAzimuth * Deg2Rad);
}

void DrawText(const string text, float x, float y) {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glRasterPos2f(x, y);
    for (int i = 0; text[i] !=   '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void Display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(GetXPos(), GetYPos(), GetZPos(), 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
    glRotatef(CubeRotation, 0, 1, 0);
    glTranslatef(CubeX, 0, 0);
    glScalef(CubeScale, CubeScale, CubeScale);
    glColor3f(1.0, 1.0, 1.0);
    glutWireCube(1.0);
    DrawText(format(" - horizontal : {}, vertical : {} - X:{:.3f} Y:{:.3f} Z:{:.3f}", CamAzimuth, CamElevation, GetXPos(), GetYPos(), GetZPos()), 0, 0);
    glutSwapBuffers();
}


void KeyBoard(unsigned char key, int x, int y){
    switch (key) {
            
        case 'a':
            CamAzimuth += 10;
            if (90 < CamAzimuth)
                CamAzimuth = 90;
            break;
        case 'd':
            CamAzimuth -= 10;
            if (CamAzimuth < -90)
                CamAzimuth = -90;
            break;
        case 'w':
            CamElevation += 10;
            if (90 < CamElevation)
                CamElevation = 90;
            break;
        case 's':
            CamElevation -= 10;
            if (CamElevation < -90)
                CamElevation = -90;
            break;
            
        case 'z':
            CamDistance += 1;
            CamDistance = 4 < CamDistance ? 1 : CamDistance;
            break;
        case 'r':
            CubeRotation += 15;
            CubeRotation = 180 < CubeRotation ? 0 : CubeRotation;
            break;
        case 't':
            CubeX += 0.2;
            CubeX = 1.0 <= CubeX ? -1.0 : CubeX;
            break;
        case 'x':
            CubeScale += 1;
            CubeScale = 3 < CubeScale ? 1 : CubeScale;
            break;
        default:
            break;
    }
    glutPostRedisplay();
}
int main(int argc, char** argv){
    glutInit(&argc, argv);
    
    glutInitDisplayMode (GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize (500, 500);
    glutInitWindowPosition (0, 0);
    glutCreateWindow("OpenGL cube Example");
    
    glClearColor(0.0, 0.0, 0.0, 1.0);
    
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, 1.0, 0.1, 10.0);
    glMatrixMode(GL_MODELVIEW);
    
    glutDisplayFunc(Display);
    glutKeyboardFunc(KeyBoard);
    glutMainLoop();
    return 0;
}
