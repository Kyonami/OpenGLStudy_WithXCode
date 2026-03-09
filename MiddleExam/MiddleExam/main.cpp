#define GL_SILENCE_DEPRECATION

#include <OpenGL/gl.h>
#include <GLUT/glut.h>
#include <math.h>

// 맥 환경에서 작성 된 코드다 보니 include 부분에서 오류가 날 수 있습니다.

#define Deg2Rad (M_PI / 180)

float Angle = 0;
float x = 0, z = 0;
float Radius = 0.5;

void CalculateCameraPos()
{
    Angle += 1;
    
    if(360 <= Angle)
        Angle = 0;
    
    x = cos(Angle * Deg2Rad) * Radius;
    z = sin(Angle * Deg2Rad) * Radius;
}

void MyDisplay()
{
    glClear (GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    CalculateCameraPos();
    gluLookAt(x, 0, z, 0, 0, 0, 0, 1, 0);
    
    // ㄱ
    glColor3f(1, 0, 0);
    glPushMatrix();
        glTranslatef(0, 0.5, 0);
        glScalef(6, 1, 1);
        glutSolidCube(0.2);
    glPopMatrix();
    glColor3f(1, 0.5, 0);
    glPushMatrix();
        glTranslatef(0.5, 0.3, 0);
        glScalef(1, 3, 1);
        glutWireCube(0.2);
    glPopMatrix();
    
    // ㅛ에서 || 부분
    glColor3f(1, 1, 0);
    glPushMatrix();
        glTranslatef(-0.2, -0.3, 0);
        glScalef(1, 2, 1);
        glutWireCube(0.2);
    glPopMatrix();
    glColor3f(0, 1, 0);
    glPushMatrix();
        glTranslatef(0.2, -0.3, 0);
        glScalef(1, 2, 1);
        glutWireCube(0.2);
    glPopMatrix();
    
    glColor3f(0, 1, 1);
    glPushMatrix();
        glTranslatef(0, -0.4, 0);
        glScalef(6, 1, 1);
        glutSolidCube(0.2);
    glPopMatrix();
    glutSwapBuffers();
}



int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("202230444 심교남 오픈지엘 중간시험");
    
    glLoadIdentity();
    glOrtho(2, 2, 2, 2, 2, 2);
    glutDisplayFunc(MyDisplay);
    glutIdleFunc(MyDisplay);
    glutMainLoop();
    return 0;
}
